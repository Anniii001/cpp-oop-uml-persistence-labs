/*
 * SafetyMonitor.cpp
 *
 * Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include <iostream>
#include "SafetyMonitor.h"

/**
 * @class SafetyMonitor
 */
/**
 * @brief Sets a firm maximum temperature and disables alarms at startup.
 */
SafetyMonitor::SafetyMonitor()
    : maxSafeLimit(80.0), safetyAlarm(false) {}

/**
 * @details Checks if the current temperature surpasses our safety limits.
 * If too hot, the alarm is triggered.
 * @param tempValue The latest temperature to review.
 */
void SafetyMonitor::checkSafety(double tempValue)
{
    if (tempValue > maxSafeLimit)
    {
        safetyAlarm = true;
        std::cout << "[WARNING] Temperature exceeded safe limit: "
        		<< tempValue << "°C\n";
    }
}

/**
 * @brief Lets you check if the system thinks something's wrong.
 * @brief true if the alarm is active.
 */
bool SafetyMonitor::isAlarmed() const
{
    return safetyAlarm;
}

/**
 * @brief Clears the alarm - returns system to a normal-not-worrying state.
 */
void SafetyMonitor::clearAlarm()
{
    safetyAlarm = false;
}
