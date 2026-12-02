/*
 * ReversiGameBoard.cpp
 *
 *  Created on: 11-Nov-2025
 *      Author: Aniket Anil Sherigar (matr : 1140116)
 */

#include <iostream>
#include <vector>

#include "ReversiBoard.h"

using namespace std;

/**
 * @class ReversiBoard
 */

/**
 *  @brief Fill board with spaces and set the 2x2 center start position.
 */

ReversiBoard::ReversiBoard()
{
	for(int r = 0; r < SIZE; ++r)
		for(int c = 0; c < SIZE; ++c)
			cells[r][c] = ' ';
	cells[3][3] = cells[4][4] = 'A';
	cells[3][4] = cells[4][3] = 'B';
}


/**
 * @brief Validate a move by checking bounds, empty spaces and flipping lines.
 */


bool ReversiBoard::isValidMove(int r, int c, Player who) const
{
	if (r < 0 || r >= SIZE || c < 0 || c >= SIZE || cells[r][c] != ' ')
		return false;

	char myDisc = (who == Player::A) ? 'A' : 'B';
	char oppDisc = (who == Player::A) ? 'B' : 'A';

	/**
	 * @brief Must find at least one direction with opponents disc followed
	 * by player.
	 */

	for(int dx = -1; dx <= 1; ++dx)
		for(int dy = -1; dy <= 1; ++dy)
		{
			if (dx == 0 && dy == 0) continue;

			int nr = r + dx, nc = c + dy;
			bool foundOpponent = false;

			while (nr >= 0 && nr < SIZE && nc >=  0 && nc < SIZE
					&& cells[nr][nc] == oppDisc)
			{
				foundOpponent = true;
				nr += dx;
				nc += dy;
			}
			if (foundOpponent && nr >= 0 && nr < SIZE && nc >= 0
					&& nc < SIZE && cells[nr][nc] == myDisc)
				return true;
		}
	return false;
}


/**
 * @brief Flip a line in direction (dr,dc) if bounded by current player's disc.
 */


bool ReversiBoard::flipDirection(int r, int c, int dr, int dc, Player who)
{
	char myDisc = (who == Player::A) ? 'A' : 'B';
	char oppDisc = (who == Player::A) ? 'B' : 'A';
	int nr = r +dr;
	int nc = c + dc;

	std::vector<std::pair<int, int>> toFlip;

	while(nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE
			&& cells[nr][nc] == oppDisc)
	{
		toFlip.push_back({nr, nc});
		nr += dr;
		nc += dc;
	}
	if(!toFlip.empty() && nr >= 0 && nr < SIZE && nc >= 0
			&& nc < SIZE && cells[nr][nc] == myDisc)
	{
		for(auto &pos : toFlip)
			cells[pos.first][pos.second] = myDisc;
		return true;
	}

	return false;
}


/**
 * @brief  Place disc and flip in all eight directions if valid.
 */


bool ReversiBoard::placeDisc(int r, int c, Player who)
{
	if (!isValidMove(r, c, who))
		return false;

	char myDisc = (who == Player::A) ? 'A' : 'B';
	cells[r][c] = myDisc;

	for(int dx = -1; dx<= 1; ++dx)
		for(int dy = -1; dy <= 1; ++dy)
			if(!(dx == 0 && dy == 0))
				flipDirection(r, c, dx, dy, who);

	return true;
}


/**
 * @brief Check existence of at least one legal move for a player.
 */


bool ReversiBoard::hasMove(Player who) const
{
	for(int r = 0; r < SIZE; ++r)
		for(int c = 0; c < SIZE; ++c)
			if (isValidMove(r, c, who))
				return true;

	return false;
}


/**
 * @brief Read-only accessor for a cell.
 */


char ReversiBoard::getCell(int r, int c) const
{
	return cells[r][c];
}


