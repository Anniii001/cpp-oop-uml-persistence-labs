/*
 * ModuloNDigit.h
 *
 *  Created on: 11-Nov-2025
 *      Author: Aniket Anil Sherigar (matr : 1140116)
 */

#ifndef MODULONDIGIT_H_
#define MODULONDIGIT_H_

#include <iostream>

/**
 * @class ModuloNDigit
 *
 * @details Represents a single digit that wraps around after
 * reaching a certain value
 * Used to model the behaviour of each digit in a Modulo N counting system.
 */

class ModuloNDigit
{
private:
	int digitVal;
	int modBase;

public:
	ModuloNDigit() : digitVal(0), modBase(10) {}
	ModuloNDigit(int inputBase, int startVal = 0);
	ModuloNDigit(const ModuloNDigit &reference);
	virtual ~ModuloNDigit();

	/**
	 * @brief Prefix Increment
	 */
	ModuloNDigit &operator++();

	/**
	 * @brief Postfix Increment
	 */
	ModuloNDigit operator++(int);
	int fetchValue() const;
	void clearDigit();
	bool isReset() const;
};

#endif /* MODULONDIGIT_H_ */
