/**
 * @file GridPosition.cpp
 *@brief Constructs a GridPosition object with a specific row and column.
 *  Created on: 30-Dec-2025
 *      Author: Aniket Anil Sherigar (matr no : 1140116)
 */

#include "GridPosition.h"

/**
 * @fn  GridPosition(char, int)
 * @brief Constructs a GridPosition object with a specific row and column.
 *
 * @param row (Character representing the row e.g. 'A', 'B', 'C',....).
 * @param column (Character representing the column e.g. 1, 2, 3,.....).
 *
 */

GridPosition::GridPosition(char row, int column)
    : row(row), column(column) {}

/**
 * @fn  GridPosition(const std::string&)
 * @brief Constructs a GridPosition from a string representation.
 *
 * The expected format is a letter followed by a number, e.g. "A5" or "C10".
 * If the string is invalid or cannot be parsed, the position is initialized
 * with row = 0 and column = 0.
 *
 * @param position (The string containing the row letter and column number).
 */

GridPosition::GridPosition(const std::string &position)
    : row(0), column(0) {
    if (position.empty()) {
        return;
    }
    row = position[0];
    if (position.size() > 1) {
        try {
            column = std::stoi(position.substr(1));
        } catch (...) {
            column = 0;
        }
    }
}

/**
 * @fn bool isValid()const
 * @brief Checks if the grid position is valid.
 *
 * A valid position must have:
 * - Row between 'A' and 'Z'
 * - Column greater than 0
 *
 * @return true if the position is valid, false otherwise.
 */

bool GridPosition::isValid() const {
    return row >= 'A' && row <= 'Z' && column > 0;
}

/**
 * @fn char getRow()const
 * @brief Returns the row character of the grid position.
 *
 * @return The row letter (e.g., 'A', 'B', ....).
 */

char GridPosition::getRow() const {
    return row;
}

/**
 * @fn int getColumn()const
 * @brief  Returns the column number of this grid position.
 *
 * @return The column index as an integer.
 */

int GridPosition::getColumn() const {
    return column;
}

/**
 * @fn  operator std::__cxx11::basic_string<char,
 *      std::char_traits<char>,std::allocator<char>>()const
 *
 * @brief Converts the GridPosition into a string representation.
 *
 * The returned format is a letter followed by a number
 *
 * @return String representation of the grid position.
 *
 */

GridPosition::operator std::string() const
{
    return std::string(1, row) + std::to_string(column);
}

/**
 * @fn bool operator <(const GridPosition&)const
 * @brief Equality operator
 *
 * Compares two GridPosition objects to determine if they refer to the same
 * grid cell.
 *
 * @param other (The other GridPosition object to compare with.
 * @return True if both row and column match, False otherwise.
 */

bool GridPosition::operator==(const GridPosition &other) const
{
    return row == other.row && column == other.column;
}

/**
 * @fn bool operator <(const GridPosition&)const
 * @brief Less-than operator for ordering GridPosition objects.
 *
 * A GridPosition is considered "less than" another if:
 * - Its row comes before the other’s row in the alphabet, or
 * - Rows are equal and its column is smaller.
 *
 * Useful for sorting or using GridPosition in ordered containers
 * such as std::set.
 *
 * @param other (The other GridPosition to compare with.
 * @return True if this position precedes the other, False otherwise.
 */


bool GridPosition::operator<(const GridPosition &other) const
{
    if (row < other.row) return true;
    if (row > other.row) return false;
    return column < other.column;
}


