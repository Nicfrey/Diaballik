#include "board.h"
#include <stdexcept>

g18::Board::Board(int size_)
{
    if (size_ <= 0)
    {
        throw std::logic_error("la taille de plateau donnee est incorrecte.");
    }

    size = size_;

    // La valeur de size_ étant forcément positive, on se permet de cast en size_t.
    squares = std::vector<std::vector<g18::Square>>(static_cast<size_t>
              (size_),
              std::vector<g18::Square>(static_cast<size_t> (size_), g18::Square()));
}

void g18::Board::setSize(int _size)
{
    size = _size;
    squares = std::vector<std::vector<g18::Square>>(static_cast<size_t>
              (size),
              std::vector<g18::Square>(static_cast<size_t> (size), g18::Square()));
}

int g18::Board::getSize() const
{
    return size;
}

bool g18::Board::isInside(g18::Position position) const
{
    if ((position.getRow() >= size || position.getRow() < 0) ||
            (position.getColumn() >= size || position.getColumn() < 0))
    {
        return false;
    }
    return true;
}

g18::Square & g18::Board::getSquare(g18::Position position)
{
    if (!isInside(position))
    {
        throw std::logic_error("la position donnee ne se trouve pas sur le plateau.");
    }
    else
    {
        // Si on arrive ici, grâce à isInside, on s'assure que les positions sont positives.
        return squares[static_cast<std::vector<int>::size_type>
                       (position.getRow())][static_cast<std::vector<int>::size_type>
                                            (position.getColumn())];
    }
}

void g18::Board::put(g18::Piece piece, g18::Position position)
{
    getSquare(position).put(piece);
}

void g18::Board::remove(g18::Position position)
{
    getSquare(position).remove();
}

bool g18::Board::isFree(g18::Position position)
{
    return getSquare(position).isFree();
}

bool g18::Board::hasColor(g18::Position position,
                          g18::PlayerColor color)
{
    return getSquare(position).hasColor(color);
}

std::optional<g18::Piece> & g18::Board::getPiece(
    g18::Position position)
{
    return getSquare(position).getPiece();
}

std::vector<g18::Position> g18::Board::getTakenSquare(
    g18::Player player)
{
    std::vector<g18::Position> listPos;

    /* La taille du plateau est définie dans le constructeur.
    On l'utilise directement plutôt que la vraie taille des vectors, nous évitant ainsi
    des histoires de cast de size_t vers du int. */

    for (int i = 0 ; i < size; ++i)
    {
        for (int j = 0; j < size; ++j)
        {
            g18::Position currentPos(i, j);
            if (hasColor(currentPos, player.getColor()))
            {
                listPos.push_back(currentPos);
            }
        }
    }
    return listPos;
}

bool g18::Board::isMyOwn(g18::Position position,
                         g18::PlayerColor color)
{
    return getSquare(position).getPiece()->getColor() == color;
}

bool g18::Board::operator==(const Board & rhs) const
{
    return size == rhs.size && squares == rhs.squares;
}

bool g18::Board::operator!=(const Board & rhs) const
{
    return !operator==(rhs);
}
