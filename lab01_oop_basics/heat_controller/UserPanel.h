/*
 * UserPanel.h
 *
 *  Created on: 14-Nov-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#ifndef USERPANEL_H_
#define USERPANEL_H_

#include <iostream>
#include <string>

/**
 * @class UserPanel
 * @brief Manages how the user communicates their chosen comfort level to the
 * controller.
 */
class UserPanel
{
private:
	/**
	 * @brief This holds the number the user entered or set.
	 */
	double chosenTemp;

public:
	/**
	 * @brief Initializes the user panel, possibly with a default setting.
	 */
	UserPanel();

	/**
	 * @details Retrieves new preference from the user-could be via screen,
	 * dial, or other control.
	 * @return the Temperature chosen by the user at this moment.
	 */
	double getSetting();

	/**
	 * @brief Shows the most recently selected temperature value.
	 * @return last remembered user-selected temperature
	 */
	double getChosenTemp() const;

};

#endif /* USERPANEL_H_ */
