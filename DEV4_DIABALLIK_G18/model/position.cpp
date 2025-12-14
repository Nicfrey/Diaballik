#include "position.h"
#include <sstream>

g18::Position::Position(int row_, int column_) : row(row_),
    column(column_) {}

int g18::Position::getRow() const
{
    return row;
}

int g18::Position::getColumn() const
{
    return column;
}

g18::Position g18::Position::next(g18::Direction direction)
{
    return Position(row + direction.getRow(),
                    column + direction.getColumn());
}

bool g18::Position::operator==(const Position & rhs) const
{
    return row == rhs.row && column == rhs.column;
}

bool g18::Position::operator!=(const Position & rhs) const
{
    return !operator==(rhs);
}

