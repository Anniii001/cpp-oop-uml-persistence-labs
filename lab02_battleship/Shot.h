/**
 * @file Shot.h
 *@brief Represents a single shot fired at a grid position.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef SHOT_H
#define SHOT_H

#include "GridPosition.h"

/**
 * @class Shot
 * @brief Represents a single shot fired at a grid position.
 *
 * A shot stores the targeted position and can be associated with an impact
 * result (NONE, HIT, SUNKEN) in the game logic.
 *
 */
class Shot
{
public:
	/**
		 * @enum Impact
	 * @brief Represents the impact result of a shot.
	 *
	 */
    enum class Impact
	{
    	NONE,   ///< Shot missed all ships.
    	HIT,    ///< Shot hit a ship but did not sink it.
       SUNKEN  ///< Shot resulted in the sinking of a ship.
    };

private:
    /**
     * @brief The grid position this shot is targeting.
         */
    GridPosition targetPosition;

public:
    /**
     * @fn  Shot(const GridPosition&)
     * @brief Constructs a Shot aimed at a specific grid position.
     *
     * @param targetPosition
     */
    Shot(const GridPosition &targetPosition);

    /**
      * @fn GridPosition getTargetPosition()const
     * @brief Returns the target position of this shot.
     *
     * @return The targeted GridPosition.
     */
    GridPosition getTargetPosition() const;
};

#endif

