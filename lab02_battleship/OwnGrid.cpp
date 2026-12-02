/**
 * @file OwnGrid.cpp
 *@brief Constructs an OwnGrid with specified dimensions.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include "OwnGrid.h"

#include <map>

/**
 * @fn  OwnGrid(int, int)
 * @brief Constructs an OwnGrid with specified dimensions.
 *
 * Initializes an empty grid to receive ship placements.
 *
 * @param rows (Number of row in the grid).
 * @param columns (Number of columns in the grid).
 */

OwnGrid::OwnGrid(int rows, int columns)
    : rows(rows), columns(columns) {}

/**
 * @fn int getRows()const
 * @brief Returns the number of rows in the grid.
 *
 * @return Row count
 */
int OwnGrid::getRows() const {
    return rows;
}

/**
 *
 * @fn int getColumns()const
 * @brief Returns the number of columns in the grid.
 *
 * @return Column count
 */
int OwnGrid::getColumns() const {
    return columns;
}

/**
 * @fn const std::vector<Ship> getShips&()const
 * @brief Returns all ships placed on the grid.
 *
 * @return Const reference to the list of placed ships.
 */
const std::vector<Ship> &OwnGrid::getShips() const {
    return ships;
}

/**
 * @fn bool placeShip(const Ship&)
 * @brief Attempts to place a ship on the grid following standard Battleship
 * rules.
 *
 *
 * @param ship (The ship to place)
 * @return True if successfully placed, False if placement violates rules.
 */
bool OwnGrid::placeShip(const Ship &ship) {
    if (!ship.isValid()) {
        return false;
    }

    // Check all occupied cells are within grid bounds
    std::set<GridPosition> occ = ship.occupiedArea();
    for (const GridPosition &p : occ) {
        if (p.getRow() < 'A' || p.getRow() >= 'A' + rows) {
            return false;
        }
        if (p.getColumn() < 1 || p.getColumn() > columns) {
            return false;
        }
    }

    // Check fleet composition limits
    std::map<int, int> maxByLength = {
        {5, 1},
        {4, 2},
        {3, 3},
        {2, 4}
    };
    std::map<int, int> currentCount;
    for (const Ship &s : ships) {
        ++currentCount[s.length()];
    }
    int len = ship.length();
    if (maxByLength.count(len) && currentCount[len] >= maxByLength[len]) {
        return false;
    }

   //No touching rule: New ship cannot intersect blocked areas of existing ships
    for (const Ship &s : ships) {
        std::set<GridPosition> blocked = s.blockedArea();
        for (const GridPosition &p : occ) {
            if (blocked.find(p) != blocked.end()) {
                return false;
            }
        }
    }

    ships.push_back(ship);
    return true;
}

/**
 * @fn Shot::Impact takeBlow(const Shot&)
 * @brief Processes an incoming shot against this grid.
 *
 * Impact determination logic:
 * 1. Records the shot position
 * 2. Checks if position contains any ship segment
 * 3. If hit: Counts total hits on that ship
 * 4. Returns SUNKEN if this hit completes the ship, HIT otherwise, NONE if miss
 *
 * @param shot (Incoming shot from opponent)
 * @return Impact result: NONE, HIT, or SUNKEN
 */
Shot::Impact OwnGrid::takeBlow(const Shot &shot) {
    GridPosition pos = shot.getTargetPosition();
    shotAt.insert(pos);

    Shot::Impact result = Shot::Impact::NONE;

    // Check each ship for hit
    for (const Ship &s : ships) {
        std::set<GridPosition> occ = s.occupiedArea();
        if (occ.find(pos) == occ.end()) {
            continue;
        }

        // Count hits already received by this ship (Excluding current shot)
        int hitCountBefore = 0;
        for (const GridPosition &p : occ) {
            if (p == pos) continue;
            if (shotAt.find(p) != shotAt.end()) {
                ++hitCountBefore;
            }
        }

        // Determine if this shot sinks the ship
        if (hitCountBefore + 1 == static_cast<int>(occ.size())) {
            result = Shot::Impact::SUNKEN;
        } else {
            result = Shot::Impact::HIT;
        }
        break;
    }

    return result;
}

/**
 * @fn const std::set<GridPosition> getShotAt&()const
 * @brief Returns all positions shot at by the opponent.
 *
 * @return Const reference to the set of shot positions.
 */
const std::set<GridPosition> &OwnGrid::getShotAt() const {
    return shotAt;
}


