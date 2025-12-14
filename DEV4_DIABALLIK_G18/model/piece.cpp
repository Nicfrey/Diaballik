#include "piece.h"
#include <stdexcept>

g18::Piece::Piece(g18::PlayerColor color_,
                  bool hasBall_) : color(color_), hasBall(hasBall_) {}

g18::PlayerColor g18::Piece::getColor() const
{
    return color;
}

bool g18::Piece::getHasBall() const
{
    return hasBall;
}

void g18::Piece::putBall()
{
    if (hasBall)
    {
        throw std::logic_error("il y a deja une balle sur le support");
    }
    hasBall = true;
}

void g18::Piece::removeBall()
{
    if (!hasBall)
    {
        throw std::logic_error("il n'y a pas de balle sur le support");
    }
    hasBall = false;
}

bool g18::Piece::operator==(g18::Piece const & rhs) const
{
    return color == rhs.color && hasBall == rhs.hasBall;
}

bool g18::Piece::operator!=(const g18::Piece & rhs) const
{
    return !operator==(rhs);
}
