/**
 * @file part2tests.cpp
 *@brief Simple assertion utility (forward declaration)
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include <iostream>
#include "Board.h"
#include "ConsoleView.h"

using namespace std;

/**
 * @fn void assertTrue(bool, string)
 * @brief Simple assertion utility (forward declaration)
 *
 * @param condition
 * @param failedMessage
 */
void assertTrue(bool condition, string failedMessage);

/**
 * @fn void part2tests()
 * @brief Executes Part 2 unit tests for board and ship placement logic.
 *
 */
void part2tests()
{
// Test Board construction and basic accessors
	 Board board(10, 10);
	    OwnGrid &grid = board.getOwnGrid();

	    // --- Fleet for the new board (no sheet tests used) ---

	    // Carrier (length 5)
	    // A1–A5:  # at A1 A2 A3 A4 A5
	    assertTrue(grid.placeShip(Ship(GridPosition{"A1"}, GridPosition{"A5"})),
	               "Carrier A1-A5 not placeable");

	    // Battleships (length 4)
	    // C1–C4:  # at C1 C2 C3 C4
	    assertTrue(grid.placeShip(Ship(GridPosition{"C1"}, GridPosition{"C4"})),
	               "Battleship C1-C4 not placeable");
	    // E1–E4:  # at E1 E2 E3 E4
	    assertTrue(grid.placeShip(Ship(GridPosition{"E1"}, GridPosition{"E4"})),
	               "Battleship E1-E4 not placeable");

	    // Destroyers (length 3)
	    // G1–G3:  # at G1 G2 G3
	    assertTrue(grid.placeShip(Ship(GridPosition{"G1"}, GridPosition{"G3"})),
	               "Destroyer G1-G3 not placeable");
	    // I1–I3:  # at I1 I2 I3
	    assertTrue(grid.placeShip(Ship(GridPosition{"I1"}, GridPosition{"I3"})),
	               "Destroyer I1-I3 not placeable");
	    // C7–E7:  # at C7 D7 E7
	    assertTrue(grid.placeShip(Ship(GridPosition{"C7"}, GridPosition{"E7"})),
	               "Destroyer C7-E7 not placeable");

	    // Submarines (length 2)
	    // A8–A9:  # at A8 A9
	    assertTrue(grid.placeShip(Ship(GridPosition{"A8"}, GridPosition{"A9"})),
	               "Submarine A8-A9 not placeable");
	    // C5–C6:  # at C5 C6
	    assertTrue(grid.placeShip(Ship(GridPosition{"H5"}, GridPosition{"H6"})),
	               "Submarine C5-C6 not placeable");
	    // F9–G9:  # at F9 G9
	    assertTrue(grid.placeShip(Ship(GridPosition{"F9"}, GridPosition{"G9"})),
	               "Submarine F9-G9 not placeable");
	    // J5–J6:  # at J5 J6
	    assertTrue(grid.placeShip(Ship(GridPosition{"J5"}, GridPosition{"J6"})),
	               "Submarine J5-J6 not placeable");

	    // View the board
	    ConsoleView view(&board);
	    view.print();
	}
