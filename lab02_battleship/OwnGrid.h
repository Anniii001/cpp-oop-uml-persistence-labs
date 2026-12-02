/**
 * @file OwnGrid.h
 *@brief Manages the player's ships and tracks incoming shots.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef OWNGRID_H
#define OWNGRID_H

#include "Ship.h"
#include "Shot.h"
#include <vector>
#include <set>

/**
 * @class OwnGrid
 * @brief Manages the player's ships and tracks incoming shots.
 *
 * The OwnGrid class represents the player's own Battleship Board.
 * It:
 * - Validates and places ships according to standard rules
 * - Processes incoming shots from the opponent
 * - Determines shot impact (miss/hit/sunken)
 * - Enforces "no touching" placement rules and fleet composition limits
 */
class OwnGrid {
private:
	/**
	 * @brief Number of rows in the grid (typically 10).
		 */
    int rows;

    /**
     * @brief Number of columns in the grid (typically 10).
         */
    int columns;

    /**
     * @brief List of all ships placed on this grid.
         */
    std::vector<Ship> ships;

    /**
     * @brief Set of all positions shot at by the opponent.
         */
    std::set<GridPosition> shotAt;

public:
    /**
     * @fn  OwnGrid(int, int)
     * @brief Constructs an OwnGrid with specified dimensions.
     *
     * @param rows
     * @param columns
     */
    OwnGrid(int rows, int columns);

    /**
     * @fn int getRows()const
     * @brief Returns the number of rows in the grid.
     *
     * @return Row count.
     */
    int getRows() const;

    /**
     * @fn int getColumns()const
     * @brief Returns the number of columns in the grid.
     *
     * @return Column count.
     */
    int getColumns() const;

    /**
     * @fn bool placeShip(const Ship&)
     * @brief Attempts to place a ship on the grid.
     *
     * Validation rules applied:
     * - Ship must be valid
     * - All positions within grid bounds
     * - Fleet limits: {5:1, 4:2, 3:3, 2:4}
     * - **No touching**: Cannot occupy blocked area of existing ships
     *
     * @param ship
     * @return true if placement succeeded, false if rules violated.
     */
    bool placeShip(const Ship &ship);

    /**
     * @fn const std::vector<Ship> getShips&()const
     * @brief Returns all ships placed on this grid.
     *
     * @return Const reference to ship list.
     */
    const std::vector<Ship> &getShips() const;

    /**
     * @fn Shot::Impact takeBlow(const Shot&)
     * @brief Processes an incoming shot from opponent.
     *
     * Returns:
     * - `Shot::Impact::NONE` if missed
     * - `Shot::Impact::HIT` if hit but ship not sunk
     * - `Shot::Impact::SUNKEN` if ship completely destroyed
     *
     * @param shot
     * @return Impact result.
     */
    Shot::Impact takeBlow(const Shot &shot);

    /**
     * @fn const std::set<GridPosition> getShotAt&()const
     * @brief Returns all positions shot at by opponent.
     *
     * @return Const reference to shot positions set.
     */
    const std::set<GridPosition> &getShotAt() const;
};

#endif
