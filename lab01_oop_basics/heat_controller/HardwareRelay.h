/*
 * HardwareRelay.h
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef HARDWARERELAY_H_
#define HARDWARERELAY_H_

#include <iostream>
#include <string>

/**
 * @class HardwareRelay
 * @brief Controls the physical switch for the room's heating element.
 */
class HardwareRelay
{
private:
	/**
	 * @brief True if the heater is currently ON.
	 */
	bool relayActive;

public:
	/**
	 * @brief Prepares the relay system, usually starting in the OFF mode.
	 */
	HardwareRelay();

	/**
	 * @brief Sends the command to start heating (Turn ON).
	 */
	void turnOn();

	/**
	 * @brief Sends the command to stop heating (Turn OFF).
	 */
	void turnOff();

	/**
	 * @brief Checks whether the heating relay is currently powering the heater.
	 * @return true if heating is active, false otherwise.
	 */
	bool isActive() const;
};

#endif /* HARDWARERELAY_H_ */
