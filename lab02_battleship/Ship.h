/**
 * @file Ship.h
 *@brief Represents a single ship on the Battleship grid.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef SHIP_H
#define SHIP_H

#include "GridPosition.h"
#include <set>

/**
 * @class Ship
 * @brief Represents a single ship on the Battleship grid.
 *
 * A ship is defined by its bow and stern positions and must be placed either
 * horizontally or vertically. Its occupied and blocked areas are used by the
 * grid to enforce placement and adjacency rules.
 *
 */
class Ship {
private:
	/**
	 * @brief Bow (front) position of the ship.
		 */
    GridPosition bow;

    /**
     * @brief Stern (rear) position of the ship.
         */
    GridPosition stern;

public:
    /**
     * @fn  Ship(const GridPosition&, const GridPosition&)
     * @brief Constructs a ship with given bow and stern positions.
     *
     * Validity (alignment, length range) is checked by isValid().
     *
     * @param bow
     * @param stern
     */
    Ship(const GridPosition &bow, const GridPosition &stern);

    /**
     * @fn bool isValid()const
     * @brief Checks whether the ship definition is valid.
     *
     * A ship is valid if:
     * - Both bow and stern are valid grid positions.
     * - It is strictly horizontal or vertical (not diagonal).
     * - Length is between 2 and 5 cells (inclusive).
     *
     * @return true if valid, false otherwise.
     */
    bool isValid() const;

    /**
     * @fn GridPosition getBow()const
     * @brief Returns the bow position of the ship.
     *
     *
     * @return Bow GridPosition.
     */
    GridPosition getBow() const;

    /**
     * @fn GridPosition getStern()const
     * @brief Returns the stern position of the ship.
     *
     * @return Stern GridPosition
     */
    GridPosition getStern() const;

    /**
     * @fn int length()const
     * @brief Returns the length of the ship in cells.
     *
     * Length is the number of occupied cells between bow and stern inclusive.
     *
     * @return Ship length.
     */
    int length() const;

    /**
     * @fn std::set<GridPosition> occupiedArea()const
     * @brief Computes all grid cells occupied by this ship.
     * For a valid ship, this is a straight horizontal or vertical line
     * between bow and stern, inclusive. For an invalid ship, the set
     * will be empty
     *
     * @return Set of occupied grid positions.
     */
    std::set<GridPosition> occupiedArea() const;

    /**
     * @fn std::set<GridPosition> blockedArea()const
     * @brief Computes the blocked area around this ship.
     *
     * The blocked area contains:
     * - All occupied cells.
     * - All 8 neighboring cells around each occupied cell (where valid).
     *
     * Used to enforce the "no touching" rule between ships.
     *
     * @return Set of blocked grid positions.
     */
    std::set<GridPosition> blockedArea() const;
};

#endif

