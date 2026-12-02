/*
 * EnergyManager.cpp
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include <iostream>
#include "EnergyManager.h"

/**
 * @class EnergyManager
 */

/**
 * @brief Initializes the heater's power to "zero" - no unnecessary energy use!
 */
EnergyManager::EnergyManager()
    : systemPower(0.0) {}

/**
 * @details Adjusts the power output depending on the current &
 * desired temperature.
 * Uses a simple step control for demonstration; tune this for smarter control!
 * ambientTemp The room's present temperature.
 * targetTemp The goal setpoint.
 */
void EnergyManager::adjustPower(double ambientTemp, double targetTemp)
{
    double difference = targetTemp - ambientTemp;
    if (difference >= 5.0)
    	// Full blast heating
        systemPower = 1.0;
    else if (difference >= 2.0)
        systemPower = 0.7;
    else if (difference >= 0.5)
        systemPower = 0.4;
    else
    	// Stop heating
        systemPower = 0.0;
}

/**
 * @details Returns the heater's current power setting.
 * Return Level of power output.
 */
double EnergyManager::getPowerOutput() const
{
    return systemPower;
}





