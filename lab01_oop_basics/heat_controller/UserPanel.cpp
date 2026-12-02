/*
 * UserPanel.cpp
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include <iostream>
#include "UserPanel.h"

/**
 * @class UserPanel
 */
/**
 * @brief Sets up the user interface, starting with a comfy default.
 */
UserPanel::UserPanel()
    : chosenTemp(22.0) {}

/**
 * @details Simulates asking the user for their temperature preference.
 * In a real system, get this from buttons, a dial, or a touchscreen!
 * @return User's chosen temperature.
 */
double UserPanel::getSetting()
{
    std::cout << "Please enter your ideal room temperature: ";
    double tempPref;
    std::cin >> tempPref;
    if (tempPref > 0)
        chosenTemp = tempPref;
    return chosenTemp;
}

/**
 * @brief Recalls the last chosen value set by the user.
 * @return The user's last set temperature preference.
 */
double UserPanel::getChosenTemp() const
{
    return chosenTemp;
}
