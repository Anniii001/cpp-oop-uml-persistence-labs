/*
 * ModuloNDigit.cpp
 *
 *  Created on: 11-Nov-2025
 *      Author: Aniket Anil Sherigar (matr : 1140116)
 */

#include "ModuloNDigit.h"
using namespace std;

/**
 * @class ModuloNDigit
 */

/**
 * @brief Constructor: Initializes digit value and modulus base.
 */

/**
 * @brief Sets up a single modulo digit.
 */

ModuloNDigit::ModuloNDigit(int inputBase, int startVal)
	: digitVal(startVal % inputBase), modBase(inputBase) {}


/**
 * @brief Copy constructor: Duplicates another digit.
 */

ModuloNDigit::ModuloNDigit(const ModuloNDigit &reference) = default;

/**
 * @brief Destructor: Handles clean-up (default here).
 */

ModuloNDigit::~ModuloNDigit() = default;

/**
 * @brief Prefix increment: Adds 1 to digit, wraps with modulus.
 */

ModuloNDigit &ModuloNDigit::operator++()
{
	digitVal = (digitVal + 1) % modBase;
	return *this;
}

/**
 * @brief Postfix increment: returns old state, then increments digit.
 */

ModuloNDigit ModuloNDigit::operator++(int)
{
	ModuloNDigit oldState(*this);
	++(*this);
	return oldState;
}

/**
 * @brief Returns the current value of the digit.
 */

int ModuloNDigit::fetchValue() const
{
	return digitVal;
}

/**
 * @brief Resets the digit value to 0.
 */

void ModuloNDigit::clearDigit()
{
	digitVal = 0;
}

/**
 * @brief Checks if digit is reset (i.e., value is 0).
 */

bool ModuloNDigit::isReset() const
{
	return digitVal == 0;
}



