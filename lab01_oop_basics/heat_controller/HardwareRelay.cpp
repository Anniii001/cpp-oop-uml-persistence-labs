/*
 * HardwareRelay.cpp
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include <iostream>
#include "HardwareRelay.h"

/**
 * @class HardwareRelay
 */
/**
 * @brief Sets up the relay, heater power initially turned off for safety.
 */
HardwareRelay::HardwareRelay()
    : relayActive(false) {}

/**
 * @brief Turns the heating system ON (if it was OFF).
 */
void HardwareRelay::turnOn()
{
    relayActive = true;
}

/**
 * @brief Turns the heater OFF.
 */
void HardwareRelay::turnOff()
{
    relayActive = false;
}

/**
 * @brief Returns the current relay status.
 * @return true if the relay is ON, otherwise false.
 */
bool HardwareRelay::isActive() const
{
    return relayActive;
}
