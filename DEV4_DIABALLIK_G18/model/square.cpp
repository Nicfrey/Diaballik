#include "square.h"
#include <stdexcept>

g18::Square::Square(): piece(std::nullopt) {}

std::optional<g18::Piece> & g18::Square::getPiece()
{
    return piece;
}

void g18::Square::put(g18::Piece piece_)
{
    if (piece)
    {
        throw std::logic_error("il y a deja une piece sur la case.");
    }
    piece = piece_;
}


bool g18::Square::isFree()
{
    return !piece.has_value();
}

bool g18::Square::hasColor(g18::PlayerColor color_)
{
    return !isFree() && piece->getColor() == color_;
}

void g18::Square::remove()
{
    if (!piece)
    {
        throw std::logic_error("il n'y a pas de piece sur la case.");
    }
    piece.reset();
}

bool g18::Square::operator==(const g18::Square & rhs) const
{
    return piece == rhs.piece;
}


bool g18::Square::operator!=(const g18::Square & rhs) const
{
    return !operator==(rhs);
}
