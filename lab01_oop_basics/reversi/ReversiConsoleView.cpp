/*
 *  ReversiGame.cpp
 *
 *  Created on: 11-Nov-2025
 *      Author: Aniket Anil Sherigar (matr : 1140116)
 */

#include "ReversiConsoleView.h"
#include "ReversiBoard.h"

#include <iostream>
#include <vector>

using namespace std;


/**
 * @brief Print column headers and each row with cell contents seperated by '|'.
 */

ReversiConsoleView::ReversiConsoleView(const ReversiBoard &ref)
												: refBoard(ref) {}

void ReversiConsoleView::show() const
{
	cout << "   ";
	for(int c = 0; c < 8; ++c)
		cout << c << " ";
	cout << endl;

	for(int r = 0; r < 8; ++r)
	{
		cout << r << " |";
		for(int c = 0; c < 8; ++c)
			cout << refBoard.getCell(r, c) << "|";
		cout << endl;

	}
}
