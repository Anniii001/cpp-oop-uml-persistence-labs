/*
 * InfoDisplay.h
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef INFODISPLAY_H_
#define INFODISPLAY_H_

#include <iostream>
#include <string>

/**
 * @class InfoDisplay
 * @brief Handles showing important information and updates to the
 * system's users.
 * @details Presents live data and alerts - the "dashboard" for your
 * room climate setup.
 */
class InfoDisplay
{
public:
     /**
      * @brief Builds the display interface module.
      */
    InfoDisplay();

    /**
     * @brief Shows the latest info: temperature, target setting,
     * and system power.
     * @param currentTemp Actual room temp right now.
     * @param targetTemp Requested setpoint.
     * @param currentPower Current heating output.
     */
    void presentData(double currentTemp, double targetTemp,
    					double currentPower) const;

    /**
     * @brief Shows the relay state and if any safety alarm is active.
     * @param relayState True if heating is on.
     * @param alarmState True if system has detected an unsafe situation.
     */
    void showRelayStatus(bool relayState, bool alarmState) const;
};

#endif /* INFODISPLAY_H_ */

