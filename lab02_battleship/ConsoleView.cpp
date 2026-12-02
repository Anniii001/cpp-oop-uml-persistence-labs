/**
 * @file ConsoleView.cpp
 *@brief Constructs a ConsoleView object linked to a specific Board
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include "ConsoleView.h"
#include <iostream>

/**
 * @fn  ConsoleView(Board*)
 * @brief Constructs a ConsoleView object linked to a specific Board
 *
 * The ConsoleView provides a console-based visualization of both the player's
 * and opponent's grids.
 *
 * @param board (Pointer to a Board object to visualize.
 */
ConsoleView::ConsoleView(Board *board)
    : board(board) {}

/**
 * @fn void fillOwn(char**)const
 * @brief Fills a character grid with the player's own board representation.
 *
 * Marks:
 * - '~' for empty water.
 * - '#' for ship positions.
 * - 'O' for hits on ships.
 * - '^' for missed shots.
 *
 * @param grid A 2D Character array to be filled with symbols representing the
 * player's board state.
 *
 */

void ConsoleView::fillOwn(char **grid) const
{
    int rows = board->getRows();
    int cols = board->getColumns();


    // Initialize grid with water (~)
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            grid[r][c] = '~';
        }
    }

    // Fill ship positions
    const std::vector<Ship> &ships = board->getOwnGrid().getShips();
    for (const Ship &s : ships)
    {
        std::set<GridPosition> occ = s.occupiedArea();
        for (const GridPosition &p : occ)
        {
            int r = p.getRow() - 'A';
            int c = p.getColumn() - 1;
            if (r >= 0 && r < rows && c >= 0 && c < cols)
            {
                grid[r][c] = '#';
            }
        }
    }

    // Mark shots received on the player's grid
    const std::set<GridPosition> &shotAt = board->getOwnGrid().getShotAt();
    for (const GridPosition &p : shotAt)
    {
        int r = p.getRow() - 'A';
        int c = p.getColumn() - 1;
        if (r < 0 || r >= rows || c < 0 || c >= cols) continue;

        char current = grid[r][c];
        if (current == '#')
        {
            grid[r][c] = 'O';
        } else if (current == '~')
        {
            grid[r][c] = '^';
        }
    }
}

/**
 * @fn void fillOpponent(char**)const
 * @brief Fills a character grid with the opponent's board representation.
 *
 * Marks:
 * - '~' for unknown water.
 * - '^' for missed shots.
 * - 'O' for successful hits.
 * - '#' for sunk ships.
 *
 * @param grid (A 2D character Array to be filled with opponent's board View)
 *
 */

void ConsoleView::fillOpponent(char **grid) const
{
    int rows = board->getRows();
    int cols = board->getColumns();

    // Initialize grid with water (~)
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            grid[r][c] = '~';
        }
    }

    // Fill shots on the opponent's grid
    const auto &shots = board->getOpponentGrid().getShotsAt();
    for (const auto &entry : shots)
    {
        const GridPosition &p = entry.first;
        Shot::Impact impact = entry.second;
        int r = p.getRow() - 'A';
        int c = p.getColumn() - 1;
        if (r < 0 || r >= rows || c < 0 || c >= cols) continue;

        if (impact == Shot::Impact::NONE)
        {
            grid[r][c] = '^';
        } else {
            grid[r][c] = 'O';
        }
    }

    // Mark sunken ships
    const std::vector<Ship> &sunken = board->getOpponentGrid().getSunkenShips();
    for (const Ship &s : sunken)
    {
        std::set<GridPosition> occ = s.occupiedArea();
        for (const GridPosition &p : occ)
        {
            int r = p.getRow() - 'A';
            int c = p.getColumn() - 1;
            if (r >= 0 && r < rows && c >= 0 && c < cols)
            {
                grid[r][c] = '#';
            }
        }
    }
}

/**
 * @fn void print()const
 * @brief Prints the current state of both player's and opponent's grids to the
 * console.
 *
 * Displays two grids side by side:
 * - Left side shows the player's own grid.
 * - Right side shows the opponent's grid.
 *
 * The view uses symbols:
 * - '~' for water
 * - '#' for ships
 * - '^' for misses
 * - 'O' for hits
 *
 * The functions dynamically allocates two temporary 2D character arrays
 * fills them using 'fillOwn()' and 'fillOpponent()', then prints them neatly
 * formatted with row and column headers.
 *
 */

void ConsoleView::print() const
{
    int rows = board->getRows();
    int cols = board->getColumns();

    // Allocate dynamic 2D arrays for grids
    char **own = new char *[rows];
    char **opp = new char *[rows];
    for (int r = 0; r < rows; ++r)
    {
        own[r] = new char[cols];
        opp[r] = new char[cols];
    }

    // Fill grids
    fillOwn(own);
    fillOpponent(opp);

    // Header line and column indicates display
    std::cout << "                    1                      1\n";
    std::cout << " ";
    for (int c = 0; c < cols; ++c)
    {
        int digit = (c + 1) % 10;
        std::cout << " " << digit;
    }
    std::cout << "   ";
    for (int c = 0; c < cols; ++c)
    {
        int digit = (c + 1) % 10;
        std::cout << " " << digit;
    }
    std::cout << "\n";

    // Print each row (A-J or more, depending on board size)
    for (int r = 0; r < rows; ++r)
    {
        char rowChar = static_cast<char>('A' + r);

        // Player's own grid row
        std::cout << rowChar << " ";
        for (int c = 0; c < cols; ++c)
        {
            std::cout << own[r][c] << " ";
        }

        // Seperator between grids
        std::cout << " ";

        // Opponent grid row
        std::cout << rowChar << " ";
        for (int c = 0; c < cols; ++c)
        {
            std::cout << opp[r][c] << " ";
        }
        std::cout << "\n";
    }

    // Clean up dynamically allocated memory
    for (int r = 0; r < rows; ++r)
    {
        delete[] own[r];
        delete[] opp[r];
    }
    delete[] own;
    delete[] opp;
}
