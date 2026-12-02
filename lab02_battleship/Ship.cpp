/**
 * @file Ship.cpp
 * @brief Constructs a Ship with given bow and stern positions.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include "Ship.h"
#include <set>

/**
 * @fn  Ship(const GridPosition&, const GridPosition&)
 * @brief Constructs a Ship with given bow and stern positions.
 *
 * The ship may be horizontal or vertical; validity is checked by isValid().
 *
 * @param bow (The bow (front) position of the ship)
 * @param stern (The stern (rear) position of the ship)
 */
Ship::Ship(const GridPosition &bow, const GridPosition &stern)
    : bow(bow), stern(stern) {}

/**
 * @fn bool isValid()const
 * @brief Checks whether the ship definition is valid.
 *
 * A ship is valid if:
 * - Bow and stern positions are valid
 * - It is strictly horizontal or vertical (not diagnol, not a point).
 * - Its length is between 2 and 5 cells (inclusive).
 *
 * @return True if the ship is valid, False otherwise.
 */
bool Ship::isValid() const {
    if (!bow.isValid() || !stern.isValid())
    {
        return false;
    }

    bool sameRow = bow.getRow() == stern.getRow();
    bool sameCol = bow.getColumn() == stern.getColumn();

    // Must be horizontal or vertical, but not a single point.
    if (!(sameRow ^ sameCol))
    {
        return false;
    }

    int len = length();
    return len >= 2 && len <= 5;
}

/**
 * @fn GridPosition getBow()const
 * @brief Returns the bow position of the ship
 *
 * @return GridPosition of the bow.
 */
GridPosition Ship::getBow() const
{
    return bow;
}

/**
 * @fn GridPosition getStern()const
 * @brief Returns the stern position of the ship.
 *
 * @return GridPosition of the stern.
 */
GridPosition Ship::getStern() const
{
    return stern;
}

/**
 * @fn int length()const
 * @brief Computes the length of the ship in grid cells.
 *
 * Length is the number of occupied cells between bow and stern inclusive.
 *
 * @return Length of the ship (Number of cells)
 */
int Ship::length() const
{
    if (bow.getRow() == stern.getRow())
    {
        int c1 = bow.getColumn();
        int c2 = stern.getColumn();
        if (c1 > c2)
        {
            int tmp = c1;
            c1 = c2;
            c2 = tmp;
        }
        return (c2 - c1) + 1;
    }
    else
    {
        int r1 = bow.getRow();
        int r2 = stern.getRow();
        if (r1 > r2)
        {
            int tmp = r1;
            r1 = r2;
            r2 = tmp;
        }
        return (r2 - r1) + 1;
    }
}

/**
 * @fn std::set<GridPosition> occupiedArea()const
 * @brief Returns all grid positions occupied by the ship.
 *
 * For a valid ship, this is a straight horizontal or vertical segment between
 * bow and stern (inclusive). For an invalid ship, the result is an empty set.
 *
 * @return Set of occupied GridPosition objects.
 */
std::set<GridPosition> Ship::occupiedArea() const {
    std::set<GridPosition> result;
    if (!isValid()) {
        return result;
    }

    if (bow.getRow() == stern.getRow()) {
        char row = bow.getRow();
        int c1 = bow.getColumn();
        int c2 = stern.getColumn();
        if (c1 > c2) {
            int tmp = c1;
            c1 = c2;
            c2 = tmp;
        }
        for (int c = c1; c <= c2; ++c) {
            result.insert(GridPosition(row, c));
        }
    } else {
        int col = bow.getColumn();
        char r1 = bow.getRow();
        char r2 = stern.getRow();
        if (r1 > r2) {
            char tmp = r1;
            r1 = r2;
            r2 = tmp;
        }
        for (char r = r1; r <= r2; ++r) {
            result.insert(GridPosition(r, col));
        }
    }
    return result;
}

/**
 * @fn std::set<GridPosition> blockedArea()const
 * @brief Returns all positions blocked by this ship, including neighbors.
 *
 * The blocked area consists of:
 * - All occupied cells of the ship.
 * - All 8 neighbors around each occupied cell (where valid).
 *
 * This is used to enforce the "no Touching" rule between ships.
 *
 * @return Set of GridPosition objects representing the blocked area
 */
std::set<GridPosition> Ship::blockedArea() const {
    std::set<GridPosition> result;
    std::set<GridPosition> occ = occupiedArea();

    for (const GridPosition &p : occ) {
        char baseRow = p.getRow();
        int baseCol = p.getColumn();
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                char r = static_cast<char>(baseRow + dr);
                int c = baseCol + dc;
                GridPosition candidate(r, c);
                if (candidate.isValid()) {
                    result.insert(candidate);
                }
            }
        }
    }
    return result;
}
