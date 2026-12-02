/*
 * EnergyManager.h
 *
 * Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef ENERGYMANAGER_H_
#define ENERGYMANAGER_H_

#include <iostream>
#include <string>

/**
 * @class EnergyManager
 * @brief Calculates and updates how much heating "muscle" is needed right now.
 */
class EnergyManager
{
private:
	/**
	 * @brief Stores how strong the heating output needs to be.
	 */
	double systemPower;

public:
     /**
      * @brief Sets up the power management unit.
      */
    EnergyManager();

    /**
     * @details Recalculates the necessary heating power based on new data.
     * @param ambientTemp What the room temperature currently is.
     * @param targetTemp What we're aiming for.
     */
    void adjustPower(double ambientTemp, double targetTemp);

    /**
     * @brief Gets back the calculated power level.
     * @return Power value the system aims to deliver.
     */
    double getPowerOutput() const;
};

#endif /* ENERGYMANAGER_H_ */

