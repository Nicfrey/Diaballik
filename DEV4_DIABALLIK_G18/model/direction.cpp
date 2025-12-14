#include "direction.h"

g18::Direction::Direction(int _row, int _column): row(_row),
    column(_column)
{}

int g18::Direction::getRow() const
{
    return row;
}

int g18::Direction::getColumn() const
{
    return column;
}

bool g18::Direction::operator==(const Direction & rhs) const
{
    return row == rhs.row && column == rhs.column;
}

bool g18::Direction::operator!=(const Direction & rhs) const
{
    return !operator==(rhs);
}


