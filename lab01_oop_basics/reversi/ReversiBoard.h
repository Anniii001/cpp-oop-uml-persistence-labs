/*
 * ReversiBoard.h
 *
 *  Created on: 11-Nov-2025
 *      Author: Aniket Anil Sherigar (matr : 1140116)
 */

#ifndef REVERSIBOARD_H_
#define REVERSIBOARD_H_

/**
 * @enum Player
 * @details ENUM is a way of giving names to values.
 *  It by default starts from 0, if not assigned.
 *  Reversi Players A and B, plus None for empty/invalid.
 */
enum class Player
{
	/**
	 * @brief empty or no player
	 */
    None,

	/**
	 * @brief Player A (disc A)
	 */
	A,

	/**
	 * @brief Player B (disc B)
	 */
	B
};

/**
 * @class ReversiBoard
 * @brief 8x8 board storing discs and providing move validation/flips.
 * @brief Board uses 'A', 'B', and space ' ' for empty cells.
 */

class ReversiBoard
{
private:
	/**
	 * @brief Board Dimension
	 */
    static const int SIZE = 8;

    /**
     * @brief Cell storage
     */
    char cells[SIZE][SIZE];

     /**
      * @details Check if placing at (r, c) for player 'who' is legal'.
      * r Row index [0..SIZE-1].
      * c Col index [0..SIZE-1].
      * who Player making the move.
      * Return true if atleast one direction flips opponent discs.
      */

    bool isValidMove(int r, int c, Player who) const;

      /**
       * @details Attempt flips along a direction from (r,c).
       * dr Row delta in [-1, 0, 1].
       * dc Col delta in [-1, 0, 1].
       */

    bool flipDirection(int r, int c, int dr, int dc, Player who);

public:

     /**
      * @brief Initialize board with standard 2x2 center opening.
      */

    ReversiBoard();

     /** @details Place a disc and flip affected lines if move is valid.
     * r Row.
     * c Column.
     * who Player to place ('A' or 'B').
     * Return true if move executed; false if invalid.
     */

    bool placeDisc(int r, int c, Player who);

     /**
      * @details Check whether 'who' has a least one legal move.
      * who Player.
      * Return true if any valid move exists.
      */
    bool hasMove(Player who) const;


     /**
      * @details Access board cell at (r,c).
      * r Row.
      * c Column.
      * Return Character in the cell ('A','B',' ').
      */

    char getCell(int r, int c) const;
};




#endif /* REVERSIBOARD_H_ */
