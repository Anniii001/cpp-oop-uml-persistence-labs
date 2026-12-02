/*
 * ReversiGame.h
 * Reversi Game board and Console view.
 *
 *  Created on: 11-Nov-2025
 *      Author: Aniket Anil Sherigar (matr : 1140116)
 */

#ifndef REVERSICONSOLEVIEW_H_
#define REVERSICONSOLEVIEW_H_

#include <iostream>
#include "ReversiBoard.h"

 /**
  * @class ReversiConsoleView
  * @brief Read-Only console renderer for a ReversiBoard.
  */

class ReversiConsoleView
{
private:
	/**
	 * @brief Reference to a board to display.
	 */

	const ReversiBoard &refBoard;

public:

     /**
      * @details Construct view bound to an existing board.
      * ref Board reference.
      */

    explicit ReversiConsoleView(const ReversiBoard &ref);


     /**
      * @brief Print coordinate header and rows with cell contents.
      */

    void show() const;
};

#endif /* REVERSICONSOLEVIEW_H_ */
