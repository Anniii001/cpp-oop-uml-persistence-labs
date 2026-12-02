/*
 *  ModuloNCounter.cpp
 *
 *  Created on: 11-Nov-2025
 *      Author: Aniket Anil Sherigar (matr : 1140116)
 */


#include "ModuloNCounter.h"
#include "ModuloNDigit.h"
using namespace std;


/**
 * @class ModuloNCounter
 */

/**
 * @brief Sets up the array of the digits for the counter.
 */

ModuloNCounter::ModuloNCounter(int units, int base)
	: digitsTotal(units), modulusBase(base)
{
	digitsArr = new ModuloNDigit[digitsTotal];
	for (int idx = 0; idx < digitsTotal; ++idx)
	{
		digitsArr[idx] = ModuloNDigit(modulusBase, 0);
	}
}

/**
 * @brief Duplicates another counter.
 */

ModuloNCounter::ModuloNCounter(const ModuloNCounter &reference)
	: digitsTotal(reference.digitsTotal),
	  modulusBase(reference.modulusBase)
{
	digitsArr = new ModuloNDigit[digitsTotal];
	for (int idx = 0; idx < digitsTotal; ++idx)
	{
		digitsArr[idx] = reference.digitsArr[idx];
	}
}

/**
 * @brief Frees the memory used for digit array.
 */

ModuloNCounter::~ModuloNCounter()
{
	delete[] digitsArr;
}

/**
 * @brief Prefix increment: Adds 1 to the counter, handles carry-over
 * between digits.
 */

ModuloNCounter &ModuloNCounter::operator++()
{
	for (int idx = 0; idx < digitsTotal; ++idx)
	{
		++digitsArr[idx];
		if (!digitsArr[idx].isReset())
		{
			break;
		}
	}
	return *this;
}

/**
 * @brief Postfix increment: Returns old state, then increments counter.
 */

ModuloNCounter ModuloNCounter::operator++(int)
{
	ModuloNCounter oldState(*this);
	++(*this);
	return oldState;
}

/**
 * @brief Prints all digits of the counter to the console
 */

void ModuloNCounter::showDigits() const
{
	for (int idx = digitsTotal - 1; idx >= 0; --idx)
	{
		cout << digitsArr[idx].fetchValue();
	}
	cout << endl;
}

/**
 * @brief Resets all digits to zero.
 */

void ModuloNCounter::clearCounter()
{
	for (int idx = 0; idx < digitsTotal; ++idx)
	{
		digitsArr[idx].clearDigit();
	}
}
