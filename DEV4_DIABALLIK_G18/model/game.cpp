#include "game.h"

g18::Game::Game(): board{g18::Board()}, current{Player(PlayerColor::BLACK)},
    opponent{Player(PlayerColor::WHITE)}, selected(std::nullopt)
{
}

void g18::Game::setBoard(int size)
{
    board.setSize(size);
}

g18::Player & g18::Game::getCurrent()
{
    return current;
}

g18::Board & g18::Game::getBoard()
{
    return board;
}

int g18::Game::getNbPass() const
{
    return nbPass;
}

int g18::Game::getNbMove() const
{
    return nbMove;
}

g18::Piece g18::Game::getSelected()
{
    if (!selected.has_value())
    {
        throw std::logic_error("il n'y a pas de position selectionnee.");
    }
    return board.getPiece(selected.value()).value();
}

std::optional<g18::Position> g18::Game::getSelectedPosition()
{
    return selected;
}

std::vector<g18::Move> g18::Game::getMoves()
{
    if (!selected.has_value())
    {
        throw std::logic_error("il n'y a pas de position selectionnee.");
    }
    std::vector<g18::Direction> listDir;
    std::vector<g18::Move> list;

    if (board.getPiece(selected.value())->getHasBall())
    {
        listDir = listDirecGetMoves();
        g18::Piece pieceWB = board.getPiece(selected.value()).value();
        g18::Position startPos = selected.value();
        for (unsigned int i = 0; i < listDir.size(); ++i)
        {
            g18::Position endPos = startPos.next(listDir[i]);
            bool seeOpponent = false;
            while (board.isInside(endPos) && !seeOpponent)
            {
                if (!board.isFree(endPos))
                {
                    if (board.isMyOwn(endPos, pieceWB.getColor()))
                    {
                        list.push_back(g18::Move(pieceWB, startPos, endPos));
                    }
                    else
                    {
                        seeOpponent = true;
                    }
                }
                endPos = endPos.next(listDir[i]);
            }
        }
    }
    else
    {
        listDir = listDirecGetMovesNbMove();
        g18::Position startPos = selected.value();
        for (unsigned int j = 0; j < listDir.size(); ++j)
        {
            g18::Position endPos = startPos.next(listDir[j]);
            if (board.isInside(endPos) && board.isFree(endPos))
            {
                int i {0};
                while (i < nbMove)
                {
                    list.push_back(g18::Move(board.getPiece(startPos).value(), startPos,
                                             endPos));
                    i++;
                    int l {1};
                    if (l < nbMove)
                    {
                        for (unsigned int k = 0; k < listDir.size(); ++k)
                        {
                            if (board.isInside(endPos.next(listDir[k])) &&
                                    board.isFree(endPos.next(listDir[k])))
                            {
                                list.push_back(g18::Move(board.getPiece(startPos).value(), startPos,
                                                         endPos.next(listDir[k])));
                            }
                        }
                    }
                }
            }
        }
    }
    list = sort(list);
    return list;
}

std::vector<g18::Move> g18::Game::sort(std::vector<g18::Move> moves)
{
    for (unsigned i = 0; i < moves.size(); ++i)
    {
        g18::Move move = moves[i];
        for (unsigned j = 0; j < moves.size(); ++j)
        {
            if (i != j && move == moves[j])
            {
                moves.erase(moves.begin() + static_cast<int> (j));
            }
        }
    }
    return moves;
}

std::vector<g18::Direction> g18::Game::listDirecGetMoves()
{
    std::vector<g18::Direction> listDir;
    listDir.push_back(g18::Direction::UP);
    listDir.push_back(g18::Direction::DOWN);
    listDir.push_back(g18::Direction::LEFT);
    listDir.push_back(g18::Direction::RIGHT);
    listDir.push_back(g18::Direction::UP_LEFT);
    listDir.push_back(g18::Direction::UP_RIGHT);
    listDir.push_back(g18::Direction::DOWN_LEFT);
    listDir.push_back(g18::Direction::DOWN_RIGHT);
    return listDir;
}

std::vector<g18::Direction> g18::Game::listDirecGetMovesNbMove()
{
    std::vector<g18::Direction> listDir;
    listDir.push_back(g18::Direction::UP);
    listDir.push_back(g18::Direction::DOWN);
    listDir.push_back(g18::Direction::LEFT);
    listDir.push_back(g18::Direction::RIGHT);
    return listDir;
}

bool g18::Game::isOver()
{
    if (getWinner().has_value())
    {
        return true;
    }
    return false;
}

void g18::Game::start(int size, bool var)
{
    nbMove = NBMOVE
             nbPass = NBPASS
                      setBoard(size);
    if (var)
    {
        for (int i = 0; i < size ; ++i)
        {
            g18::Position pos (0, i);
            if (i == 1 || i == (size - 2))
            {
                board.put(g18::Piece(g18::PlayerColor::BLACK, false), pos);
            }
            else
            {
                board.put(g18::Piece(g18::PlayerColor::WHITE, false), pos);
            }
        }
        board.getPiece(g18::Position(0, ((size - 1) / 2)))->putBall();
        for (int i = 0; i < size ; ++i)
        {
            g18::Position pos ((size - 1), i);
            if (i == 1 || i == (size - 2))
            {
                board.put(g18::Piece(g18::PlayerColor::WHITE, false),
                          pos);
            }
            else
            {
                board.put(g18::Piece(g18::PlayerColor::BLACK, false),
                          pos);
            }
        }
        board.getPiece(g18::Position(size - 1, ((size - 1) / 2)))->putBall();
    }
    else
    {
        for (int i = 0; i < size ; ++i)
        {
            g18::Position pos (0, i);
            board.put(g18::Piece(g18::PlayerColor::WHITE, false), pos);
        }
        board.getPiece(g18::Position(0, (size - 1) / 2))->putBall();
        for (int i = 0; i < size ; ++i)
        {
            g18::Position pos (size - 1, i);
            board.put(g18::Piece(g18::PlayerColor::BLACK, false),
                      pos);
        }
        board.getPiece(g18::Position(size - 1, (size - 1) / 2))->putBall();
    }
    if (isOver())
    {
        throw std::logic_error("la partie est deja terminee.");
    }
}

void g18::Game::select(g18::Position position)
{
    if (!board.isInside(position))
    {
        throw std::logic_error("la position indiquee ne se trouve pas sur le plateau.");
    }

    if (board.isFree(position))
    {
        throw std::logic_error("la position indiquee ne contient pas de piece.");
    }

    if (!board.isMyOwn(position, current.getColor()))
    {
        throw std::logic_error("la position indiquee ne correspond pas a l'une de vos pieces.");
    }

    if (board.getPiece(position)->getHasBall() && nbPass == 0)
    {
        throw std::logic_error("vous n'avez plus de passes disponibles pour selectionner cette piece.");
    }

    if (!board.getPiece(position)->getHasBall() && nbMove == 0)
    {
        throw std::logic_error("vous n'avez plus de mouvements disponibles pour selectionner cette piece.");
    }

    selected = position;
}

void g18::Game::unselect()
{
    selected.reset();
}

void g18::Game::move(g18::Move & move)
{
    std::vector<g18::Move> moves = getMoves();
    bool trueMove {false};
    for (unsigned i = 0; i < moves.size(); ++i)
    {
        if (moves[i] == move)
        {
            trueMove = true;
        }
    }
    if (!trueMove)
    {
        throw std::logic_error("le mouvement donne n'est pas un mouvement correct.");
    }
    g18::Piece currentPiece = move.getPiece();
    g18::Position startPos = move.getStart();
    g18::Position endPos = move.getEnd();

    if (!board.isFree(endPos) &&
            board.getPiece(endPos)->getColor() == current.getColor())
    {
        if (nbPass == 0)
        {
            throw std::logic_error("vous ne pouvez plus faire de passes.");
        }
        board.getPiece(startPos)->removeBall();
        board.getPiece(endPos)->putBall();
        nbPass--;
        notifyObservers();
    }
    else
    {
        board.remove(startPos);
        board.put(currentPiece, endPos);
        int nbMove_ = std::abs(startPos.getRow() - endPos.getRow()) +
                      std::abs(startPos.getColumn() - endPos.getColumn());
        nbMove = nbMove - nbMove_;
        notifyObservers();
    }
    if (!hasMoves())
    {
        skipTurn();
    }
    selected.reset();
}

std::optional<g18::Player> g18::Game::getWinner()
{
    std::optional<g18::Player> _winner;

    if (checkAntiGame())
    {
        _winner = current;
        return _winner;
    }
    else
    {
        _winner = checkLine();
        return _winner;
    }
}

void g18::Game::skipTurn()
{
    if (nbMove != 2 || nbPass != 1)
    {
        nbMove = NBMOVE
                 nbPass = NBPASS
                          swapPlayers();
        notifyObservers();
    }
    else
    {
        throw std::logic_error("vous ne pouvez pas passer votre tour si vous n'avez pas fait au moins un mouvement.");
    }
}


void g18::Game::swapPlayers()
{
    if (!isOver())
    {
        g18::Player temp = opponent;
        opponent = current;
        current = temp;
    }
}

std::vector<g18::Direction> g18::Game::listDirecCheckAnti()
{
    std::vector<g18::Direction> listDir;
    listDir.push_back(g18::Direction::UP_RIGHT);
    listDir.push_back(g18::Direction::RIGHT);
    listDir.push_back(g18::Direction::UP_RIGHT);
    return listDir;
}

bool g18::Game::hasMoves() const
{
    return nbMove != 0 || nbPass != 0;
}

bool g18::Game::checkAntiGame()
{
    std::vector<g18::Position> takenSquare =  board.getTakenSquare(
                opponent);
    size_t l = 0;
    int k = 0;
    for (unsigned i = 0; i < takenSquare.size(); ++i)
    {
        g18::Position currentPos = takenSquare[i];
        if (currentPos.getColumn() == 0 ||
                currentPos.getColumn() == board.getSize())
        {
            bool found {true};
            std::vector<g18::Direction> listDir = listDirecCheckAnti();
            while (found)
            {
                g18::Position oldPos{currentPos};
                ++l;
                for (unsigned j = 0; j < listDir.size(); ++j)
                {
                    if (board.isInside(currentPos.next(listDir[j])) &&
                            !board.isFree(currentPos.next(listDir[j])) &&
                            board.isMyOwn(currentPos.next(listDir[j]), opponent.getColor()))
                    {
                        k = k + opponentPiece(currentPos);
                        currentPos = currentPos.next(listDir[j]);
                    }
                }
                if (oldPos == currentPos)
                {
                    found = false;
                }
            }
        }
    }
    if (l == takenSquare.size() && k >= 3)
    {
        return true;
    }
    else
    {

        return false;
    }
}

int g18::Game::opponentPiece(g18::Position pos)
{
    if (current.getColor() == g18::PlayerColor::WHITE)
    {
        if (board.isInside(pos.next(g18::Direction::UP)) &&
                !board.isFree(pos.next(g18::Direction::UP)) &&
                !board.isMyOwn(pos.next(g18::Direction::UP),
                               g18::PlayerColor::BLACK))
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        if (board.isInside(pos.next(g18::Direction::DOWN)) &&
                !board.isFree(pos.next(g18::Direction::DOWN)) &&
                !board.isMyOwn(pos.next(g18::Direction::DOWN),
                               g18::PlayerColor::WHITE))
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
}

std::optional<g18::Player> g18::Game::checkLine()
{
    std::optional<g18::Player> winner;

    // Vérification première ligne (noir sur ligne blanche)
    for (int i = 0; i < board.getSize(); i++)
    {
        std::optional<g18::Piece> p = board.getSquare(g18::Position(0,
                                      i)).getPiece();
        if (p->getColor() == g18::PlayerColor::BLACK && p->getHasBall())
        {
            if (current.getColor() == g18::PlayerColor::BLACK)
            {
                return current;
            }
            else
            {
                return opponent;
            }
        }
    }

    // Vérification dernière ligne (blanc sur ligne noire)
    for (int i = 0; i < board.getSize(); i++)
    {
        std::optional<g18::Piece> p = board.getSquare(g18::Position(
                                          board.getSize() - 1, i)).getPiece();
        if (p->getColor() == g18::PlayerColor::WHITE && p->getHasBall())
        {
            if (current.getColor() == g18::PlayerColor::WHITE)
            {
                return current;
            }
            else
            {
                return opponent;
            }
        }
    }

    return winner;
}


