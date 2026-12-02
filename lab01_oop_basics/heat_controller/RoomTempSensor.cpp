/*
 * RoomTempSensor.cpp
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include <iostream>
#include "RoomTempSensor.h"

/**
 * class RoomTempSensor
 */
/**
 * @brief Starts the thermometer with a neutral temperature (20.0).
 */
RoomTempSensor::RoomTempSensor()
    : measuredTemp(20.0) {}

/**
 * @brief Update the latest observed temperature in the room.
 * @param tempReading A fresh value from any temperature measuring gadget.
 */
void RoomTempSensor::recordTemperature(double tempReading)
{
    measuredTemp = tempReading;
}

/**
 * @brief Get the most recently sensed temperature.
 * @return Room temperature, as it is now.
 */
double RoomTempSensor::getMeasured() const
{
    return measuredTemp;
}
