/*
 * RoomTempSensor.h
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef ROOMTEMPSENSOR_H_
#define ROOMTEMPSENSOR_H_

#include <iostream>
#include <string>

/**
 * @class RoomTempSensor
 * @brief It senses and updates the room's current temperature reading.
 * @details Keeps an updated record of the current temperature inside the room.
 * This acts as a "Thermometer" for the climate system, constantly learning
 * how warm or cool the space is.
 */
class RoomTempSensor
{
private:

	/**
	 * @brief The measured Room Temperature.
	 */
	double measuredTemp;

public:

	/**
	 * @brief Sets up the temperature sensor with an initial value.
	 */
	RoomTempSensor();

	/**
	 * @brief Updates the stored temperature based on a new reading.
	 * @param tempReading is a new measurement taken from the sensor.
	 */
    void recordTemperature(double tempReading);

    /**
     * @brief Takes the currently stored temperature value
     * @return the most recent recorded temperature
     */
    double getMeasured() const;

};



#endif /* ROOMTEMPSENSOR_H_ */
