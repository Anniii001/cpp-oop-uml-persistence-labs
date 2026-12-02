/**
 * @file Board.cpp
 *
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 *
 *  @brief Constructs a Board object with specified number of rows and columns.
 */

#include "Board.h"
/**
 *
 * @brief Constructs a Board object with specified number of rows and columns.
 *
 * Initializes both the player's own grid and the opponent's grid using
 * the given dimensions.
 *
 * @param rows (The number of rows in each grid)
 * @param columns (The number of columns in each grid)
 */
Board::Board(int rows, int columns)
    : ownGrid(rows, columns), opponentGrid(rows, columns) {}

/**
 *
 * @brief Retrieves the number of rows in the grid.
 *
 * @return The number of rows in the player's grid.
 */

int Board::getRows() const
{
    return ownGrid.getRows();
}

/**
 *
 * @brief Retrieves the number of columns in the grid.
 *
 * @return The number of columns in the player's grid.
 */

int Board::getColumns() const
{
    return ownGrid.getColumns();
}

/**
 *
 * @brief Provides access to the player's own grid.
 *
 * @return Reference to the OwnGrid object representing the player's board.
 */

OwnGrid &Board::getOwnGrid()
{
    return ownGrid;
}

/**
 *
 * @brief Provides access to the opponent's grid.
 *
 * @return Reference to the OpponentGrid object representing the opponent's
 * board.
 */

OpponentGrid &Board::getOpponentGrid()
{
    return opponentGrid;
}


