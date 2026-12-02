/*
 * InfoDisplay.cpp
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include <iostream>
#include "InfoDisplay.h"

/**
 * @class InfoDisplay
 */

/**
 * @brief No special setup for display - just ready to print values.
 */
InfoDisplay::InfoDisplay() {}

/**
 * @brief Shows the latest status: temperature, user goal, and heating power.
 * @param currentTemp Live reading.
 * @param targetTemp Target set.
 * @param currentPower Power being used (as a ratio).
 */
void InfoDisplay::presentData(double currentTemp, double targetTemp,
								double currentPower) const
{
    std::cout << "[Info] Room: " << currentTemp
              << "°C | Goal: " << targetTemp
              << "°C | Heater Power: " << 100 * currentPower << "%\n";
}

/**
 * @brief Shows whether the heater relay is ON, plus any safety warnings.
 * @param relayState True if the relay is ON.
 * @param alarmState True if a safety alarm is active.
 */
void InfoDisplay::showRelayStatus(bool relayState, bool alarmState) const
{
    std::cout << "[Status] Heater: "
              << (relayState ? "RUNNING" : "OFF")
              << " | Safety: " << (alarmState ? "ALERT" : "OK") << "\n";
}
