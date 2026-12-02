#include <iostream>

#include "ReversiConsoleView.h"

using namespace std;

int main()
{
	/**
	 * @brief Program entry: handles all game turns and input logic.
	 */

	ReversiBoard gameBoard;
	ReversiConsoleView gameView(gameBoard);

	/**
	 * @brief Prints welcome message for Reversi gameplay.
	 */

	Player who = Player::A;
	cout <<"--- Reversi Game ---" << endl;

	while (gameBoard.hasMove(who))
	{
		/**
		 * @brief Shows the board before each move.
		 */

		/**
		 * @brief Prompts player for move entry each turn.
		 */

		gameView.show();
		int r, c;
		cout << ((who == Player::A) ? "A" : "B" )
				<< "'s turn. Enter Row and Column: ";
		cin >> r >> c;

		/**
		 * @brief Checks if the chosen move is allowed on the board.
		 */


		if(!gameBoard.placeDisc(r, c, who))
		{
			cout << "Invalid move, Please Try Again. \n";
			continue;
		}

		/**
		 * @brief Switches player for the next round after a move.
		 */

		who = (who == Player::A) ? Player::B : Player::A;
	}

	/**
	 * @brief Displays board after each move and at game end.
	 */

	/**
	 * @brief Final message; notifies when game finishes.
	 */

	gameView.show();
	cout << "Game Finished! Please Check the Winner" << endl;



	return 0;
}
