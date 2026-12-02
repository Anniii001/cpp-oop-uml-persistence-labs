#include <iostream>
#include <cstdlib>
#include "ModuloNCounter.h"

using namespace std;

int main()
{
	/**
	 * @details Entry point. Shows menu and handles counter demos for users.
	 * Prompts users for values and simulates single & multi-digit counters.
	 * Uses console to show real-time counter output.
	 * @return Returns 0 if the program exits without errors.
	 */

    cout << "----------ModuloNCounter----------" << endl << endl;

    /**
     * @details Handle single-digit counter demo.
     * User picks modulus and how many times to count up.
     */

    int modInput, loopNum;
    cout << "Enter modulus for single-digit counter: ";
    cin >> modInput;
    cout << "Enter number of increments to display: ";
    cin >> loopNum;
    cout << "\nSingle Digit Counter Test:" << endl;

    ModuloNDigit digitOne(modInput);
    for (int n = 0; n < loopNum; ++n)
    {
        cout << digitOne.fetchValue() << " ";
        digitOne++;
    }
    cout << endl;

    /**
     * @details Runs multi-digit counter test.
     * User provides digit count, modulus, and number of cycles to show.
     */

    int totalDigits, baseUnit, countDisplay;
    cout << "\nEnter number of digits for multi-digit counter : ";
    cin >> totalDigits;
    cout << "Enter modulus for each digit: ";
    cin >> baseUnit;
    cout << "Enter number of increments to display: ";
    cin >> countDisplay;
    cout << "\nMulti-Digit Counter Test "
    		"(" << totalDigits << " digits, mod " << baseUnit << "):" << endl;

    ModuloNCounter multDigits(totalDigits, baseUnit);
    for (int x = 0; x < countDisplay; ++x)
    {
        multDigits.showDigits();
        ++multDigits;
    }

    cout << endl << "\nModuloNCounter Resetted" << endl;

    return 0;
}
