/**
 * ClimateController.cpp
 *
 * Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 *
 */

#include <iostream>
#include "ClimateController.h"

/**
 * @class ClimateController
 */

/**
 * @ details Assembles the entire climate management system; starts with a
 * comfy default temperature.
 */
ClimateController::ClimateController()
    : desiredTemp(22.0) {}

/**
 * @brief Sets the new temperature goal - what the user wants!
 * @param newTemp User-specified setpoint.
 */
void ClimateController::setDesiredTemp(double newTemp)
{
    desiredTemp = newTemp;
}

/**
 * @details Processes a newly observed room temperature.
 *  This is the heartbeat for the system, linking all components.
 * @param newReading The most recent sensor value.
 */
void ClimateController::updateAll(double newReading)
{
    sensorUnit.recordTemperature(newReading);
    safetyUnit.checkSafety(sensorUnit.getMeasured());

    if (safetyUnit.isAlarmed())
    {
        relayUnit.turnOff();
        displayUnit.presentData(sensorUnit.getMeasured(), desiredTemp, 0.0);
        displayUnit.showRelayStatus(false, true);
        return;
    }

    powerUnit.adjustPower(sensorUnit.getMeasured(), desiredTemp);

    if (sensorUnit.getMeasured() < desiredTemp - 0.5)
        relayUnit.turnOn();
    else if (sensorUnit.getMeasured() > desiredTemp + 0.5)
        relayUnit.turnOff();

    displayUnit.presentData(sensorUnit.getMeasured(), desiredTemp,
    		powerUnit.getPowerOutput());
    displayUnit.showRelayStatus(relayUnit.isActive(), safetyUnit.isAlarmed());
}

/**
 * @brief Prints an at-a-glance view of the system's state.
 */
void ClimateController::systemStatus() const
{
    displayUnit.presentData(sensorUnit.getMeasured(), desiredTemp,
    		powerUnit.getPowerOutput());
    displayUnit.showRelayStatus(relayUnit.isActive(), safetyUnit.isAlarmed());
}
