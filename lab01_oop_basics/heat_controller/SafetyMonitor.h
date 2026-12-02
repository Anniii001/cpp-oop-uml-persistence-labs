/*
 * SafetyMonitor.h
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef SAFETYMONITOR_H_
#define SAFETYMONITOR_H_

#include <iostream>
#include <string>

/**
 * @class SafetyMonitor
 * @brief Watches over the temperature to make sure things don't
 * get too hot.
 */
class SafetyMonitor
{
private:
	/**
	 * @brief Where is the limit for safe operation?
	 */
	double maxSafeLimit;

	/**
	 * @brief Is the system currently signalling a problem?
	 */
	bool safetyAlarm;

public:
	/**
	 * @brief Creates the safety system, defaulting all values.
	 */
	SafetyMonitor();

	/**
	 * @details Checks if the provided temperature is within safe boundaries.
	 * Activates an internal warning if value exceed what's allowed.
	 */
	void checkSafety(double tempValue);

	/**
	 * @brief Returns whether the system currently thinks there's a trouble.
	 * @return true if something unsafe was noticed, otherwise false.
	 */
	bool isAlarmed() const;

	/**
	 * @brief Resets the safety alarm, marking the system as safe.
	 */
	void clearAlarm();

};

#endif /* SAFETYMONITOR_H_ */
