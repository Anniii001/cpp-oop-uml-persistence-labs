/*
 * ClimateController.h
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef CLIMATECONTROLLER_H_
#define CLIMATECONTROLLER_H_

#include <iostream>
#include <string>
#include "RoomTempSensor.h"
#include "HardwareRelay.h"
#include "UserPanel.h"
#include "SafetyMonitor.h"
#include "EnergyManager.h"
#include "InfoDisplay.h"

/**
 * @class ClimateController
 * @brief Oversees room temperature control by connecting and orchestrating
 * all subsystems.
 * @details Tracks what the user wants, checks the room conditions, and makes
 * sure the system stays safe and comfortable.
 */
class ClimateController
{
private:
	/**
	 * @brief Tracks ongoing readings from the room.
	 */
    RoomTempSensor sensorUnit;

    /**
     * @brief Physically turns heating device ON or OFF.
     */
    HardwareRelay relayUnit;

    /**
     * @brief Collects the user's desired temperature.
     */
    UserPanel operatorPanel;

    /**
     * @brief Keeps an eye on safety and prevents overheating.
     */
    SafetyMonitor safetyUnit;

    /**
     * @brief Decides on power needed to reach/maintain the setpoint.
     */
    EnergyManager powerUnit;

    /**
     * @brief Shows system info on a user interface.
     */
    InfoDisplay displayUnit;

    /**
     * @brief Preferred temperature as set by user
     */
    double desiredTemp;

public:
    /**
     * @brief Sets up all the management components for the climate system.
     */
    ClimateController();

    /**
     * @details Change the temperature goal for the room, as set by the user.
     * newTemp The latest temperature target chosen by the user.
     */
    void setDesiredTemp(double newTemp);

    /**
     * @details Main routine triggered when new sensor data or user
     * changes arrive.
     * newReading Current observed room temperature.
     * It updates sensors, reviews safety status, organizes power, and
     * It updates everything accordingly.
     */
    void updateAll(double newReading);

    /**
     * @details Presents an overview of the climate system as it stands
     * - great for display or debugging.
     */
    void systemStatus() const;
};

#endif /* CLIMATECONTROLLER_H_ */


