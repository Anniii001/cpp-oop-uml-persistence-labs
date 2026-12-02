/**
 * @file OpponentGrid.cpp
 * @brief Constructs an OpponentGrid with specified dimensions
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include "OpponentGrid.h"

#include <set>

/**
 * @fn  OpponentGrid(int, int)
 * @brief Constructs an OpponentGrid with specified dimensions
 *
 * Initializes an empty grid to track shots fired at the opponent.
 *
 * @param rows (Number of rows in the grid)
 * @param columns (Number of columns in the grid)
 */
OpponentGrid::OpponentGrid(int rows, int columns)
    : rows(rows), columns(columns) {}

/**
 * @fn int getRows()const
 * @brief Returns the number of rows in the grid.
 *
 * @return The row count.
 */
int OpponentGrid::getRows() const {
    return rows;
}

/**
 * @fn int getColumns()const
 * @brief Returns the number of column in the grid.
 *
 * @return The column count.
 */
int OpponentGrid::getColumns() const {
    return columns;
}


/**
 * @fn void shotResult(const Shot&, Shot::Impact)
 * @brief Records the result of a shot fired at the opponent.
 *
 * Updates the shot history and handles special case when a ship is SUNKEN:
 * 1. Records the shot result at the target position.
 * 2. if SUNKEN, reconstructs the ship by expanding from hit positions in all
 *    4 directions.
 * 3. Determines ship orientation (horizontal/vertical) and calculates bow/stern
 *    positions
 * 4. Adds the reconstructed ship to the sunken ships list if valid
 *
 * @param shot (The shot that was fired)
 * @param impact (The result of the shot (NONE, HIT, SUNKEN)).
 */
void OpponentGrid::shotResult(const Shot &shot, Shot::Impact impact)
{
    GridPosition pos = shot.getTargetPosition();
    shots[pos] = impact;

    if (impact == Shot::Impact::SUNKEN)
    {


    	/**
    	 * Reconstruct ship from connected HIT / SUNKEN positions around the
    	 * sunken position.
    	 * Expands in 4 directions: Left, Right, Up, Down, until non-hit
    	 * positions found.
    	 */
        std::set<GridPosition> occupied;
        occupied.insert(pos);

        char r = pos.getRow();
        int c = pos.getColumn();

        // Expand Left
        int cc = c - 1;
        while (cc >= 1)
        {
            GridPosition left(r, cc);
            auto it = shots.find(left);
            if (it != shots.end() &&
                (it->second == Shot::Impact::HIT ||
                		it->second == Shot::Impact::SUNKEN))
            {
                occupied.insert(left);
                --cc;
            } else

            {
                break;
            }
        }

        // Expand Right
        cc = c + 1;
        while (cc <= columns)
        {
            GridPosition right(r, cc);
            auto it = shots.find(right);
            if (it != shots.end() &&
                (it->second == Shot::Impact::HIT ||
                		it->second == Shot::Impact::SUNKEN))
            {
                occupied.insert(right);
                ++cc;
            } else

            {
                break;
            }
        }

        // Expand up
        char rr = static_cast<char>(r - 1);
        while (rr >= 'A') {
            GridPosition up(rr, c);
            auto it = shots.find(up);
            if (it != shots.end() &&
                (it->second == Shot::Impact::HIT ||
                		it->second == Shot::Impact::SUNKEN))
            {
                occupied.insert(up);
                --rr;
            } else

            {
                break;
            }
        }

        // Expand down
        rr = static_cast<char>(r + 1);
        while (rr < static_cast<char>('A' + rows)) {
            GridPosition down(rr, c);
            auto it = shots.find(down);
            if (it != shots.end() &&
                (it->second == Shot::Impact::HIT ||
                		it->second == Shot::Impact::SUNKEN))
            {
                occupied.insert(down);
                ++rr;
            } else

            {
                break;
            }
        }

        // Determine ship orientation and calculate bow/stern
        bool horizontal = false;
        bool vertical = false;
        for (const GridPosition &p : occupied)
        {
            if (p.getRow() != r)
            {
                vertical = true;
            }
            if (p.getColumn() != c)
            {
                horizontal = true;
            }
        }

        GridPosition bow = pos;
        GridPosition stern = pos;

        if (horizontal && !vertical)
        {
        	// Horizontal ship: find min/max column
            int minC = c;
            int maxC = c;
            for (const GridPosition &p : occupied)
            {
                if (p.getColumn() < minC) minC = p.getColumn();
                if (p.getColumn() > maxC) maxC = p.getColumn();
            }
            bow = GridPosition(r, minC);
            stern = GridPosition(r, maxC);
        } else if (vertical && !horizontal)
        {
        	// Vertical ship: find min/max row
            char minR = r;
            char maxR = r;
            for (const GridPosition &p : occupied)
            {
                if (p.getRow() < minR) minR = p.getRow();
                if (p.getRow() > maxR) maxR = p.getRow();
            }
            bow = GridPosition(minR, c);
            stern = GridPosition(maxR, c);
        }

        // Add reconstructed ship if valid
        Ship s(bow, stern);
        if (s.isValid())
        {
            sunkenShips.push_back(s);
        }
    }
}

/**
 * @fn const std::map<GridPosition,Shot::Impact> getShotsAt&()const
 * @brief Returns all shots fired at the opponent and their results.
 *
 * @return Const reference to the shot history map.
 */
const std::map<GridPosition, Shot::Impact> &OpponentGrid::getShotsAt() const
{
    return shots;
}

/**
 * @fn const std::vector<Ship> getSunkenShips&()const
 * @brief Returns all ships confirmed as sunken on the opponent's grid.
 *
 * @return Const reference to the list of sunken ships.
 */
const std::vector<Ship> &OpponentGrid::getSunkenShips() const
{
    return sunkenShips;
}


