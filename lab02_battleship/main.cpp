
 /**
  * @file main.cpp
  *
  *  Created on: 30-Dec-2025
  *      Author: Aniket Anil Sherigar (matr no : 1140116)
  */

/**
 * @mainpage Battleship (Warships) – Lab 2 Documentation
 *
 * @section intro Project by
 *
 * - Name:- Aniket Anil Sherigar
 * - Course:- MSc in Electrical Engineering and Information Technology
 * - Major:- Automation
 * - Matriculation no:- 1140116
 *
 * @section Introduction
 *
 * This project implements an object-oriented model of the classic game
 * Battleship as specified in the APT Lab 2 exercise sheet. The goal is to
 * replace the paper sheet: a player can arrange ships on a grid, track the
 * opponent's shots, and record the results of own shots. Multi-player
 * networking is intentionally out of scope; interaction with the opponent
 * still happens verbally.
 *
 * The state of a Battleship game cannot be represented by board fields
 * alone. Additional information is required, such as ship distances, the
 * exact number of ships of each length, and whether a hit sinks a ship.
 * The model in this project captures all of these aspects.
 *
 * @section structure Project structure
 *
 * The project is divided into several core classes:
 * - GridPosition: Immutable representation of a single board coordinate
 *   (row 'A'..'Z', column >= 1). Provides validation, conversion to
 *   string (e.g. "B10"), equality, and ordering from top-left to
 *   bottom-right.
 * - Ship: Immutable ship defined by its bow and stern GridPositions.
 *   Valid ships are horizontal or vertical with length between 2 and 5.
 *   Provides length(), occupiedArea(), and blockedArea(). The blocked
 *   area is the occupied fields plus all surrounding fields used to
 *   enforce the "ships may not touch" rule.
 * - OwnGrid: Represents the player's own board. Stores ships and tracks
 *   incoming shots. Offers placeShip(), takeBlow(), getShips(), and
 *   access to the set of fields that have been shot at. placeShip()
 *   enforces all arrangement rules.
 * - OpponentGrid: Represents what the player knows about the opponent's
 *   board. Stores shots and their impacts (NONE, HIT, SUNKEN) and can
 *   keep track of sunken opponent ships.
 * - Board: Aggregates an OwnGrid and an OpponentGrid to represent the
 *   complete state from one player's perspective for a configurable
 *   board size (e.g. 10x10).
 * - ConsoleView: Renders the current Board state as ASCII graphics on
 *   the console. It uses '~' for untouched water, '#' for intact ship
 *   cells, 'O' for hits on ships, and '^' for missed shots. The left
 *   grid shows own ships, the right grid shows knowledge about the
 *   opponent.
 * - Shot: Encapsulates a single shot at a GridPosition and the enum
 *   Shot::Impact (NONE, HIT, SUNKEN) used by OwnGrid and OpponentGrid.
 *
 * @section rules Arrangement rules
 *
 * The model follows the German Battleship rules:
 * - Ships may not touch each other; even corner contact is forbidden.
 * - Ships must be placed horizontally or vertically on the grid.
 * - Ships may touch the border of the grid.
 * - Each player has exactly 10 ships:
 *   - 1 carrier (length 5)
 *   - 2 battleships (length 4)
 *   - 3 destroyers (length 3)
 *   - 4 submarines (length 2)
 *
 * OwnGrid::placeShip() checks all of these conditions. It computes each
 * new ship's occupied and blocked areas and ensures that the occupied
 * area does not intersect the blocked area of any previously placed
 * ship. It also ensures the total count per length does not exceed the
 * allowed fleet composition.
 *
 * @section shots Shots and impacts
 *
 * Shots are represented by the Shot class and processed by
 * OwnGrid::takeBlow() and OpponentGrid::shotResult():
 * - OwnGrid::takeBlow() returns NONE if the shot hits water, HIT if a
 *   ship is hit but not yet sunk, and SUNKEN if this hit sinks the ship.
 *   The method uses the intersection of a ship's occupied fields with
 *   all previous hits to decide whether the current hit is the final one.
 * - OpponentGrid::shotResult() records the impact of shots fired by the
 *   user at the opponent. From this information, it can reconstruct
 *   which opponent ships are sunken and their bow/stern positions.
 *
 * ConsoleView then updates its character arrays so that:
 * - On the own grid, '#' marks intact ship cells, 'O' marks hits on own
 *   ships, '^' marks misses, and '~' marks untouched water.
 * - On the opponent grid, 'O' marks known hits (HIT or SUNKEN), '^'
 *   marks known misses, and '~' marks unknown cells (never shot).
 *
 * @section tests Test modules
 *
 * The program provides three test drivers:
 * - part1tests(): Verifies basic behavior of GridPosition and Ship and
 *   simple Board/OwnGrid/OpponentGrid construction.
 * - part2tests(): Builds a 10x10 Board, checks valid/invalid ship
 *   placements, and arranges a complete fleet on the OwnGrid.
 * - part3tests(): Simulates shots on both grids to create misses, hits,
 *   and sunken ships, then renders the result via ConsoleView.
 *
 * Use the Classes and Files tabs in this documentation to inspect each
 * class interface and the test code in detail.
 */




#include <iostream>
#include "Board.h"
#include "ConsoleView.h"
#include "GridPosition.h"
#include "Ship.h"
#include "Shot.h"

using namespace std;

/**
 * @fn void part1tests()
 * @brief Executes the first group of unit tests.
 *
 * Tests fundamental components:
 * - GridPosition creation, validation, and comparison
 * - Ship construction and position calculations
 * - Basic Board initialization
 *
 */
void part1tests();

/**
 * @fn void part2tests()
 * @brief Executes the second group of unit tests.
 *
 * Tests core game mechanics:
 * - Shot processing and impact detection
 * - Ship damage and sinking logic
 * - Grid state updates after attacks
 */
void part2tests();

/**
 * @fn void part3tests()
 * @brief Executes the third group of unit tests.
 *
 * Tests complete game flow:
 * - Board visualization via ConsoleView
 * - Win/loss conditions
 * - Full game cycle simulation
 *
 */
void part3tests();

/**
 * @fn int main()
 * @brief Entry point for the Battleship test suite.
 *
 * Runs all test groups sequentially and reports progress to stdout.
 * Each test group is executed independently to isolate failures.
 *
 * @return 0 on successful completion of all tests.
 */

int main()
{
    cout << "Running part 1 tests..." << endl;
    part1tests();
    cout << "Running part 2 tests..." << endl;
    part2tests();
    cout << "Running part 3 tests..." << endl;
    part3tests();

}
