/**
 * @file Shot.cpp
 *@brief Constructs a Shot aimed at a specific grid position.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include "Shot.h"

/**
 * @fn  Shot(const GridPosition&)
 * @brief Constructs a Shot aimed at a specific grid position.
 *
 * @param targetPosition (The position this shot is targetting.
 */
Shot::Shot(const GridPosition &targetPosition)
    : targetPosition(targetPosition) {}

/**
 * @fn GridPosition getTargetPosition()const
 * @brief Returns the target position of this shot.
 *
 * @return The GridPosition that this shot is aimed at.
 */
GridPosition Shot::getTargetPosition() const {
    return targetPosition;
}


