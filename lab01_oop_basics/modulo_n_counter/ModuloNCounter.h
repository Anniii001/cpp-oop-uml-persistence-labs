
/*
 * ModuloNCounter.h
 *
 *  Created on: 11-Nov-2025
 *      Author: Aniket Anil Sherigar (matr : 1140116)
 */

#ifndef MODULONCOUNTER_H_
#define MODULONCOUNTER_H_

#include <iostream>
#include "ModuloNDigit.h"

/**
 * @class ModuloNCounter
 *
 * @details Represents a counter with Multiple digits,
 *  each digit obeys Modulo N wrapping.
 *	This models counters like digital Clocks or Odometers.
 */

class ModuloNCounter
{
private:
	ModuloNDigit *digitsArr;
	int digitsTotal;
	int modulusBase;

public:
	ModuloNCounter(int units, int base);
	ModuloNCounter(const ModuloNCounter &reference);
	virtual ~ModuloNCounter();

	/**
	 * @brief Prefix Increment
	 */
	ModuloNCounter &operator++();

	/**
	 * @brief Postfix Increment
	 */
	ModuloNCounter operator++(int);
	void showDigits() const;
	void clearCounter();
};

#endif /* MODULONCOUNTER_H_ */
