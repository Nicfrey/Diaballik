#include "move.h"

g18::Move::Move(g18::Piece piece_, g18::Position start_,
                g18::Position end_): piece(piece_), start(start_), end(end_) {}

g18::Piece g18::Move::getPiece() const
{
    return piece;
}

g18::Position g18::Move::getStart() const
{
    return start;
}

g18::Position g18::Move::getEnd() const
{
    return end;
}

bool g18::Move::operator==(const Move & rhs) const
{
    return piece == rhs.piece && start == rhs.start && end == rhs.end;
}

bool g18::Move::operator!=(const Move & rhs) const
{
    return !operator==(rhs);
}
