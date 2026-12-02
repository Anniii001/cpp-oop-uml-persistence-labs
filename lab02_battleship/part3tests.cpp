/**
 * @file part3tests.cpp
 *
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 *
 * @brief Simple assertion utility (forward declaration)
 */

#include <iostream>
#include "Board.h"
#include "Shot.h"
#include "ConsoleView.h"

using namespace std;

/**
 * @fn void assertTrue(bool, string)
 * @brief Simple assertion utility (forward declaration)
 *
 * @param condition
 * @param failedMessage
 */
void assertTrue(bool condition, string failedMessage); // from part1tests.cpp

/**
 * @fn void part3tests()
 * @brief Executes Part 3 unit tests for shot processing and game completion
 *
 */
void part3tests()
{
    Board board(10, 10);
    OwnGrid &own = board.getOwnGrid();
    OpponentGrid &opp = board.getOpponentGrid();

    int ownSunkenCount = 0;

    // Place a ship and test misses/hits/sunken.

    // Carrier (5)
       own.placeShip(Ship(GridPosition{"A1"}, GridPosition{"A5"}));

       // Battleships (4)
       own.placeShip(Ship(GridPosition{"C1"}, GridPosition{"C4"}));
       own.placeShip(Ship(GridPosition{"E1"}, GridPosition{"E4"}));

       // Destroyers (3)
       own.placeShip(Ship(GridPosition{"G1"}, GridPosition{"G3"}));
       own.placeShip(Ship(GridPosition{"I1"}, GridPosition{"I3"}));
       own.placeShip(Ship(GridPosition{"C7"}, GridPosition{"E7"}));

       // Submarines (2)
       own.placeShip(Ship(GridPosition{"A8"}, GridPosition{"A9"}));
       own.placeShip(Ship(GridPosition{"C5"}, GridPosition{"C6"}));
       own.placeShip(Ship(GridPosition{"F9"}, GridPosition{"G9"}));
       own.placeShip(Ship(GridPosition{"J5"}, GridPosition{"J6"}));

       // Misses in empty water
       bool validate = own.takeBlow(Shot(GridPosition{"B10"}))
    		   == Shot::Impact::NONE;
       assertTrue(validate, "B10 should be a miss");

      validate = own.takeBlow(Shot(GridPosition{"H10"}))
    		   == Shot::Impact::NONE;
       assertTrue(validate,"H10 should be a miss");

      validate = own.takeBlow(Shot(GridPosition{"D10"}))
		       == Shot::Impact::NONE;
       assertTrue(validate,"D10 should be a miss");

          // Partial damage on carrier A1–A5
      validate = own.takeBlow(Shot(GridPosition{"A1"}))
    		   == Shot::Impact::HIT;
       assertTrue(validate, "A1 should be HIT");

      validate = own.takeBlow(Shot(GridPosition{"A2"}))
    		   == Shot::Impact::HIT;
       assertTrue(validate,"A2 should be HIT");

      validate = own.takeBlow(Shot(GridPosition{"A3"}))
          		   == Shot::Impact::HIT;
	  assertTrue(validate,"A3 should be HIT");

          // Sink submarine A8–A9
	  validate = own.takeBlow(Shot(GridPosition{"A8"}))
			  == Shot::Impact::HIT;
	  assertTrue(validate,"A8 should be HIT on A8-A9");

          if (own.takeBlow(Shot(GridPosition{"A9"})) == Shot::Impact::SUNKEN)
          {
              ownSunkenCount++;
          } else {
              assertTrue(false, "A9 should sink submarine A8-A9");
          }

          // Sink destroyer C7–E7
      validate = own.takeBlow(Shot(GridPosition{"C7"}))
    		  == Shot::Impact::HIT;
	  assertTrue(validate,"C7 should be HIT on C7-E7");

	  validate = own.takeBlow(Shot(GridPosition{"D7"}))
			  == Shot::Impact::HIT;
	  assertTrue(validate,"D7 should be HIT on C7-E7");
          if (own.takeBlow(Shot(GridPosition{"E7"})) == Shot::Impact::SUNKEN)
          {
              ownSunkenCount++;

          } else {
              assertTrue(false, "E7 should sink destroyer C7-E7");
          }

          // Extra hits on other ships (not yet sunk)
      validate = own.takeBlow(Shot(GridPosition{"C1"}))
    		  == Shot::Impact::HIT;
	  assertTrue(validate,"C1 (battleship) should be HIT");

	  validate = own.takeBlow(Shot(GridPosition{"G1"}))
			  == Shot::Impact::HIT;
	  assertTrue(validate,"G1 (destroyer) should be HIT");

          if (ownSunkenCount >= 2) {
              cout << "At least two of your ships are sunken." << endl;
          } else if (ownSunkenCount == 1) {
              cout << "One of your ships is sunken." << endl;
          }

          // Shots on OPPONENT grid (more hits + misses)

          // Misses
          opp.shotResult(Shot(GridPosition{"A10"}), Shot::Impact::NONE);
          opp.shotResult(Shot(GridPosition{"J10"}), Shot::Impact::NONE);
          opp.shotResult(Shot(GridPosition{"D9"}),  Shot::Impact::NONE);

          // Hit and then sink B3–B5
          opp.shotResult(Shot(GridPosition{"B3"}), Shot::Impact::HIT);
          opp.shotResult(Shot(GridPosition{"B4"}), Shot::Impact::HIT);
          opp.shotResult(Shot(GridPosition{"B5"}), Shot::Impact::SUNKEN);

          // Hit and then sink G8–H8
          opp.shotResult(Shot(GridPosition{"G8"}), Shot::Impact::HIT);
          opp.shotResult(Shot(GridPosition{"H8"}), Shot::Impact::SUNKEN);

          // Partial damage on destroyer F2–F4
          opp.shotResult(Shot(GridPosition{"F2"}), Shot::Impact::HIT);
          opp.shotResult(Shot(GridPosition{"F3"}), Shot::Impact::HIT);
          // still not sunk, last field F4 unknown

          // Show both grids with # / O / ^ / ~ according to ConsoleView rules
          ConsoleView view(&board);
          view.print();
      }
