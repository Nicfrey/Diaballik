#include "player.h"

g18::Player::Player(g18::PlayerColor color_): color(color_) {}

g18::PlayerColor g18::Player::getColor() const
{
    return color;
}

bool g18::Player::operator==(const g18::Player & rhs) const
{
    return color == rhs.color;
}

bool g18::Player::operator!=(const g18::Player & rhs) const
{
    return !operator==(rhs);
}
