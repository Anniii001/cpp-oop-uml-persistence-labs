/**
 * @file ConsoleView.h
 *@brief Provides a console - based visual representation of the game Board.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef CONSOLEVIEW_H
#define CONSOLEVIEW_H

#include "Board.h"

/**
 * @class ConsoleView
 * @brief Provides a console - based visual representation of the game Board.
 *
 * The ConsoleView class allows the player to visualize both their own grid and
 * the opponent's grid in a text - based layout. It uses symbols to represent
 * ships, hits, misses, and empty water. This class does not modify the board's
 * state - It only reads data and formats it for console output.
 *
 */

class ConsoleView
{
private:
	/**
	 * @brief Pointer to the Board object being displayed.
     *
     * Used to access both the player's and opponent's grids for visualization.
     */
    Board *board;

    /**
     * @fn void fillOwn(char**)const
     * @brief Fills the character grid with the player's view of their own board.
     *
     * Symbols used:
     * - `~` : Empty water
     * - `#` : Ship segment
     * - `O` : Hit on ship
     * - `^` : Missed shot
     *
     * @param grid (A 2D character array to fill with the player's grid state).
     */
    void fillOwn(char **grid) const;

    /**
     * @fn void fillOpponent(char**)const
     * @brief Fills the character grid with the player's view of the opponent's board.
     *
     * Symbols used:
     * - `~` : Unknown water
     * - `^` : Missed shot
     * - `O` : Successful hit
     * - `#` : Sunk ship
     *
     * @param grid
     */
    void fillOpponent(char **grid) const;

public:
    /**
     * @fn  ConsoleView(Board*)
     * @brief Constructs a ConsoleView object linked to a given Board.
     *
     * @param board (Pointer to the Board instance to display).
     */
    explicit ConsoleView(Board *board);

    /**
     * @fn void print()const
     * @brief Prints the current state of both the player's and opponent's grids.
     *
     * Displays two grids side by side in the console: the player's board
     * on the left and the opponent's board on the right.
     *
     */
    void print() const;
};

#endif

