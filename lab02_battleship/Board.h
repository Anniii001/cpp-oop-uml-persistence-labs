/**
 * @file Board.h
 * @brief Represents the game board containing both the player's and
 * opponent's grids.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef BOARD_H
#define BOARD_H

#include "OwnGrid.h"
#include "OpponentGrid.h"

/**
 * @class Board
 * @brief Represents the game board containing both the player's and
 * opponent's grids.
 *
 * The Board class manages two grids:
 * - An OwnGrid that represents the player's ships and attacks received.
 * - An OpponentGrid that represents the player’s view of the opponent’s board.
 *
 * It provides accessors for grid dimensions and references to each grid.
 */

class Board
{
private:
/**
 * @brief The player's own grid.
 *
 * Contains information about the player's ship placement and hits received.
 */
    OwnGrid ownGrid;

 /**
  * @brief The opponent's grid.
  *
  * Tracks shots fired at the opponent and their results.
  */
    OpponentGrid opponentGrid;

public:

 /**
  * @brief Constructs a new Board with the given dimensions.
  *
  * @fn  Board(int, int)
  * Initializes both the own grid and opponent grid to the specified number
  * of rows and columns.
  *
  * @param rows The number of rows in each grid.
  * @param columns The number of columns in each grid.
  */
    Board(int rows, int columns);

 /**
  * @brief Gets the number of rows in the board.
  * @fn int getRows()const
  *
  * @return The number of rows in the player's grid.
  */
    int getRows() const;

  /**
   * @fn int getColumns()const
   * @brief Gets the number of columns in the board.
   *
   * @return The number of columns in the player's grid.
   */
    int getColumns() const;

 /**
  * @fn OwnGrid getOwnGrid&()
  * @brief Returns a reference to the player's own grid.
  *
  * @return Reference to the OwnGrid object.
  */
    OwnGrid &getOwnGrid();

 /**
  * @fn OpponentGrid getOpponentGrid&()
  * @brief Returns a reference to the opponent's grid.
  *
  * @return Reference to the OpponentGrid object.
  */
    OpponentGrid &getOpponentGrid();
};

#endif
