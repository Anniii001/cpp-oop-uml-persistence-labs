/**
 * @file GridPosition.h
 *
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 *
 * @brief Represents a position on a grid using a row (latter) and column
 * (number).
 */

#ifndef GRIDPOSITION_H
#define GRIDPOSITION_H

#include <string>

/**
 * @class GridPosition
 * @brief Represents a position on a grid using a row (latter) and column
 * (number).
 *
 * A GridPosition stores coordinates commonly used in grid-based games.
 * Each position is specified by a row (e.g., 'A', 'B', 'C',.....) and a
 * column (e.g., 1, 2, 3,...).
 *
 */

class GridPosition {
private:
	/**
	 * @brief The row character (e.g., 'A', 'B', ...).
	 */
    char row;

    /**
     * @brief The column number (1, 2, 3, ...).
     */
    int column;

public:
    /**
     * @fn  GridPosition(char, int)
     * @brief Constructs a GridPosition with a specific row and column.
     *
     * @param row (The row character (A-Z)).
     * @param column (The column index (positive integer)).
     */
    GridPosition(char row, int column);

    /**
     * @fn  GridPosition(const std::string&)
     * @brief Constructs a GridPosition from a string representation.
     *
     * The expected format is a letter followed by a number, for example:
     * `"A5"`, `"B10"`, or `"J3"`.
     *
     * @param position (String containing the grid position (e.g., "A5").
     */
    GridPosition(const std::string &position);

    /**
     * @fn bool isValid()const
     * @brief Checks whether this GridPosition is valid.
     *
     * A position is valid if:
     * - Row is between 'A' and 'Z', and
     * - Column is greater than 0.
     *
     * @return True if valid; False otherwise.
     */
    bool isValid() const;

    /**
     * @fn char getRow()const
     * @brief Returns the row character of the position.
     *
     * @return The row letter
     */
    char getRow() const;

    /**
     * @fn int getColumn()const
     * @brief Returns the column number of the position.
     *
     * @return The column index
     */
    int getColumn() const;

    /**
     * @fn  operator std::__cxx11::basic_string<char,std::char_traits<char>,
     *      std::allocator<char>>()const
     * @brief The returned string is in the same format as the constructor
     * input (e.g., "C7").
     *
     * @return String representation of the position.
     */
    operator std::string() const;

    /**
     * @fn bool operator ==(const GridPosition&)const
     * @brief Compares this position with another for equality.
     *
     * @param other (The other`
     * @return
     */
    bool operator==(const GridPosition &other) const;

    /**
     * @fn bool operator ==(const GridPosition&)const
     * @brief Compares this position with another for ordering.
     *
     * Defines a strict weak ordering based on row first and then column.
     * Useful for storing GridPosition objects in ordered containers such as std::set.
     *
     * @param other (The other GridPosition to compare with).
     * @return True if this position precedes the other
     */
    bool operator<(const GridPosition &other) const;
};

#endif

