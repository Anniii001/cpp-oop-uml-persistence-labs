/**
 * @file OpponentGrid.h
 *@brief Tracks shots fired at the opponent and reconstructed sunken ships.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef OPPONENTGRID_H
#define OPPONENTGRID_H

#include "Shot.h"
#include "Ship.h"
#include <map>
#include <vector>

/**
 * @class OpponentGrid
 * @brief Tracks shots fired at the opponent and reconstructed sunken ships.
 *
 * The OpponentGrid maintains the player's view of attacks made against the
 * opponent.
 * It records shot results (miss/hit/sunken) and automatically reconstructs ship
 * positions when a ship is confirmed sunk.
 *
 * Key features:
 * - Records all shots and their impact results
 * - Reconstructs ship positions from connected HIT/SUNKEN positions
 * - Maintain a list of confirmed sunken ships
 *
 */

class OpponentGrid {
private:
	/**
	 * Number of rows in the grid.
		 */
    int rows;

    /**
     * Number of columns in the grid.
         */
    int columns;

    /**
     * @brief Map of all shots fired, mapping position to impact result.
     *
     * Key: GridPosition of the shot
     * Value: Shot::Impact (NONE, HIT, SUNKEN)
         */
    std::map<GridPosition, Shot::Impact> shots;

    /**
     * @brief List of ships confirmed as sunken through gameplay.
     *
     * Populated when shotResult receives Shot::Impact::SUNKEN.
         */
    std::vector<Ship> sunkenShips;

public:
    /**
     * @fn  OpponentGrid(int, int)
     * @brief Constructs an OpponentGrid with specified dimensions.
     *
     * @param rows
     * @param columns
     */
    OpponentGrid(int rows, int columns);

    /**
     * @fn int getRows()const
     * @brief Returns the number of rows in the grid.
     *
     * @return Row count
     */
    int getRows() const;

    /**
     * @fn int getColumns()const
     * @brief Returns the number of columns in the grid.
     *
     * @return Column count
     */
    int getColumns() const;

    /**
     * @fn void shotResult(const Shot&, Shot::Impact)
     * @brief Records the result of a shot fired at the opponent.
     *
     * Updates the shot history. If the impact is SUNKEN, automatically
     * reconstructs the ship by finding connected HIT/SUNKEN positions
     * in all four directions and adds it to sunkenShips.
     *
     * @param shot
     * @param impact
     */
    void shotResult(const Shot &shot, Shot::Impact impact);

    /**
     * @fn const std::map<GridPosition,Shot::Impact> getShotsAt&()const
     * @brief Returns all shots fired and their results.
     *
     * @return Const reference to the shots map.
     */
    const std::map<GridPosition, Shot::Impact> &getShotsAt() const;

    /**
     * @fn const std::vector<Ship> getSunkenShips&()const
     * @brief Returns all confirmed sunken ships.
     *
     * @return Const reference to the list of sunken ships.
     */
    const std::vector<Ship> &getSunkenShips() const;
};

#endif

