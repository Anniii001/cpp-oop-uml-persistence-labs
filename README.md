# Advanced Programming Techniques (C++ OOP, UML, STL & Boost)

![C++](https://img.shields.io/badge/Language-C%2B%2B17-00599C) ![OOP](https://img.shields.io/badge/Design-OOP%20%7C%20MVC%20%7C%20UML-blue) ![STL](https://img.shields.io/badge/Libraries-STL%20%7C%20Boost%20%7C%20JSON-green) ![Docs](https://img.shields.io/badge/Docs-Doxygen-orange)

> Three progressive C++ software engineering laboratories completed at **Hochschule Darmstadt** covering **portable object-oriented design**, **operator overloading**, **functional system decomposition**, **STL container & set-theoretic game logic with unit testing**, **polymorphic CSV persistence**, and **Boost TCP/JSON client integration**—all written under strict coding standards (80-char line limit, zero platform-specific headers, full Doxygen documentation).

## Lab Overview

| Lab | Project(s) | Core C++ & Software Engineering Concepts |
| :--- | :--- | :--- |
| **Lab 1** (`lab01_oop_basics/`) | Reversi Board, Modulo-N Counter, 7-Component Heat Controller | Encapsulation, `enum` state modeling, dynamic memory & RAII destructors, prefix/postfix `++` operator overloading, functional OOP decomposition, Doxygen |
| **Lab 2** (`lab02_battleship/`) | Battleship (*Schiffe versenken*) Engine & Test Suite | Immutable value types, `std::set` / `std::map` / `std::vector`, set-intersection placement & sinking rules, MVC separation (`Board` vs. `ConsoleView`), 3-part unit tests |
| **Lab 3** (Architecture) | Student Database (`StudentDb` + `SimpleUI`) | Abstract base classes (`Course`), `std::unique_ptr`, `Boost.Date_Time`, polymorphic stream serialization (CSV), `Boost.Asio` TCP client & `Boost.JSON` parsing |

---

## Project Details & UML Architectures

### Lab 1: OOP Foundations, Operator Overloading & Functional Decomposition

1. **Reversi Board (`lab01_oop_basics/reversi/`):**
   * Implemented `ReversiBoard` (8×8 board with enumerated cell states, move legality checks across all 8 directions, and automatic disc flipping) separated cleanly from `ReversiConsoleView` (which queries board state via pointer/reference in `print()`).
   * Interactive console loop in `main.cpp` for turn-by-turn placement and live board rendering.
2. **Modulo-N Counter (`lab01_oop_basics/modulo_n_counter/`):**
   * Refactored procedural C counters into two cooperating classes: `ModuloNDigit` (single-digit overflow counter) and `ModuloNCounter` (dynamically allocated $m$-digit counter supporting binary, octal, decimal, and hexadecimal bases `2 / 8 / 10 / 16`).
   * Overloaded both **prefix (`++counter`)** and **postfix (`counter++`)** increment operators with proper carry-propagation and return semantics, plus clean destructor memory release.
3. **Heat Controller (`lab01_oop_basics/heat_controller/`):**
   * Decomposed a smart radiator thermostat into **7 functional OOP classes** with complete Doxygen API documentation: `ClimateController`, `RoomTempSensor`, `UserPanel`, `InfoDisplay`, `HardwareRelay`, `SafetyMonitor`, and `EnergyManager`.

---

### Lab 2: Battleship Engine — STL Containers, Set Theory & Unit Testing

Modeled the German Battleship (*Schiffe versenken*) ruleset from a player's perspective using immutable value objects, STL associative containers, and strict Model-View separation.

```mermaid
classDiagram
    class Board {
        -ownGrid: OwnGrid
        -opponentGrid: OpponentGrid
        +Board(rows: int, columns: int)
        +getOwnGrid() OwnGrid&
        +getOpponentGrid() OpponentGrid&
    }
    class OwnGrid {
        -ships: vector~Ship~
        -shotAt: set~GridPosition~
        +placeShip(ship: const Ship&) bool
        +takeBlow(shot: const Shot&) Shot::Impact
    }
    class OpponentGrid {
        -shots: map~GridPosition, Shot::Impact~
        -sunkenShips: vector~Ship~
        +shotResult(shot: const Shot&, impact: Shot::Impact) void
    }
    class Ship {
        -bow: GridPosition
        -stern: GridPosition
        +isValid() bool
        +length() int
        +occupiedArea() set~GridPosition~
        +blockedArea() set~GridPosition~
    }
    class GridPosition {
        -row: char
        -column: int
        +isValid() bool
        +operator std::string() string
        +operator<(other: GridPosition) bool
    }
    class Shot {
        -targetPosition: GridPosition
        +getTargetPosition() GridPosition
    }
    class ConsoleView {
        -board: Board*
        +print() void
    }

    Board *-- "1" OwnGrid
    Board *-- "1" OpponentGrid
    OwnGrid *-- "0..10" Ship
    OpponentGrid *-- "0..10" Ship
    Ship *-- "2" GridPosition
    ConsoleView --> Board
    OwnGrid ..> Shot
    OpponentGrid ..> Shot
```

* **Immutable Value Types (`GridPosition`, `Ship`):** `GridPosition` validates `'A'..'Z'` and `column >= 1`, supports string construction/casting (`"B10"`), and implements `operator<` (top-left to bottom-right ordering) specifically so positions can serve as keys in `std::set` and `std::map`. `Ship` validates horizontal/vertical alignment and lengths `2–5`.
* **Set-Theoretic Placement & Sinking (`OwnGrid`, `OpponentGrid`):**
  * Enforces the no-touching rule by computing `Ship::blockedArea()` (occupied cells + 8-neighbors) and verifying `blockedArea ∩ newShip.occupiedArea == ∅` via `std::set_intersection`.
  * Enforces fleet limits (`1×5`, `2×4`, `3×3`, `4×2`) via `std::map<int, int>`.
  * `OwnGrid::takeBlow()` detects `NONE`, `HIT`, and `SUNKEN` (when prior hits intersecting a ship equal `length - 1`), while `OpponentGrid::shotResult()` reconstructs sunken enemy ship bow/stern coordinates from hit records.
* **Console View & Automated Verification:** `ConsoleView::print()` renders Own and Opponent grids side-by-side (`~` water, `#` ship, `O` hit, `^` miss). Verified across three dedicated test suites (`part1tests.cpp`, `part2tests.cpp`, `part3tests.cpp`).

---

### Lab 3: Student Database — Polymorphism, Persistence & Boost Networking (Architecture)

Designed an MVC student-management system separating domain logic (`StudentDb`) from console I/O (`SimpleUI`):

```mermaid
classDiagram
    class SimpleUI {
        +SimpleUI(db: StudentDb&)
        +run() void
    }
    class StudentDb {
        -students: map~int, Student~
        -courses: map~int, unique_ptr~const Course~~
        +write(out: ostream&) void
        +read(in: istream&) void
    }
    class Course {
        <<abstract>>
        -courseKey: unsigned int
        -title: string
        -major: unsigned char
        -creditPoints: float
        +~Course()*
        +write(out: ostream&)* void
    }
    class BlockCourse {
        -startDate: boost::gregorian::date
        -endDate: boost::gregorian::date
    }
    class WeeklyCourse {
        -dayOfWeek: boost::date_time::weekdays
    }
    class Student {
        -matrikelNumber: unsigned int
        -dateOfBirth: boost::gregorian::date
        -enrollments: vector~Enrollment~
    }
    class Address {
        -street: string
        -postalCode: unsigned short
        -cityName: string
    }
    class Enrollment {
        -grade: float
        -semester: string
        -course: Course*
    }

    SimpleUI --> StudentDb
    StudentDb *-- "*" Student
    StudentDb *-- "*" Course
    Student *-- "1" Address
    Student *-- "*" Enrollment
    Enrollment --> "1" Course
    Course <|-- BlockCourse
    Course <|-- WeeklyCourse
```

* **Memory & Type Design:** Stores polymorphic `BlockCourse` and `WeeklyCourse` objects via `std::unique_ptr<const Course>`, optimizes `Course::major` storage internally as an `unsigned char` mapped via static `majorById`, and keeps `Address` immutable.
* **Delegated CSV Persistence:** Implements `virtual void write(std::ostream&)` and `read(std::istream&)` across `StudentDb`, `Course`/`BlockCourse`/`WeeklyCourse`, `Student`, and `Enrollment` using semicolon-delimited records while keeping `SimpleUI` free of serialization logic.
* **Live Test-Data Client (Boost):** Connects over TCP via `boost::iostreams` to `www.hhs.users.h-da.cloud:4242` (`generate` / `quit` with explicit stream `flush()`), parsing incoming student profiles with **Boost.JSON**.

---

## Key Learnings

* **Designing for STL Compatibility:** Implementing strict weak ordering (`operator<`) and immutability on small domain classes like `GridPosition` unlocks `std::set`, `std::map`, and `<algorithm>` set intersections, turning complex 2D collision checks into a few readable lines.
* **Strict MVC & Library-Ready Code:** Keeping all `std::cin`/`std::cout` out of model classes (`ReversiBoard`, `Board`, `StudentDb`) makes every domain class directly unit-testable and reusable across different UIs.
* **Documentation & Portability Discipline:** Enforcing portable ISO C++ (no `<windows.h>`/`<conio.h>`), 80-character line limits, tight local variable scopes, and Doxygen docstrings produces maintainable, self-documenting codebases.

---

## Repository Structure

```text
├── lab01_oop_basics/
│   ├── reversi/                 # ReversiBoard, ReversiConsoleView, main.cpp, Doxyfile
│   ├── modulo_n_counter/        # ModuloNDigit, ModuloNCounter, main.cpp, Doxyfile
│   └── heat_controller/         # 7-class thermostat decomposition, main.cpp, Doxyfile
├── lab02_battleship/            # Board, OwnGrid, OpponentGrid, Ship, GridPosition, Shot,
│                                # ConsoleView, main.cpp & part1-3tests.cpp
├── .gitignore
├── LICENSE
└── README.md
```

---

## Build & Run (g++ / C++17)

Any project compiles directly from the terminal with `g++` (no IDE required):

```bash
# Example 1: Compile & run Lab 2 Battleship + Unit Tests
cd lab02_battleship
g++ -std=c++17 -Wall -Wextra *.cpp -o battleship
./battleship

# Example 2: Compile & run Lab 1 Reversi
cd ../lab01_oop_basics/reversi
g++ -std=c++17 -Wall -Wextra *.cpp -o reversi
./reversi

# Optional: Regenerate Doxygen HTML documentation
doxygen APT_LAB2_Battleship_Aniket.doxyfile
```

```bash
git clone [https://github.com/](https://github.com/)AniketSherigar/cpp-oop-uml-persistence-labs.git
```
