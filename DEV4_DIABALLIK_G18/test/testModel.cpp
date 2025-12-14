#include <stdexcept>
#include "catch.hpp"
#include "../model/game.h"
#include "../model/direction.h"


TEST_CASE("Testing Player")
{
    SECTION("testGetColor case BLACK")
    {
        g18::Player player (g18::PlayerColor::BLACK);
        REQUIRE(player.getColor() == g18::PlayerColor::BLACK);
    }
    SECTION("testGetColor case WHITE")
    {
        g18::Player player (g18::PlayerColor::WHITE);
        REQUIRE(player.getColor() == g18::PlayerColor::WHITE);
    }

    SECTION("testEquals when compared to itself")
    {
        g18::Player player (g18::PlayerColor::WHITE);
        REQUIRE(player == player);
    }
    SECTION("testEquals case true")
    {
        g18::Player p1(g18::PlayerColor::WHITE);
        g18::Player p2(g18::PlayerColor::WHITE);
        REQUIRE(p1 == p2);
    }
    SECTION("testEquals case false")
    {
        g18::Player p1(g18::PlayerColor::WHITE);
        g18::Player p2(g18::PlayerColor::BLACK);
        REQUIRE_FALSE(p1 == p2);
    }
}

TEST_CASE("Testing Position")
{
    SECTION("testGetRow case zero")
    {
        g18::Position pos (0, 0);
        REQUIRE(pos.getRow() == 0);
    }
    SECTION("testGetRow case neg")
    {
        g18::Position pos (-52, 53);
        REQUIRE(pos.getRow() == -52);
    }
    SECTION("testGetRow case pos")
    {
        g18::Position pos (2, 53);
        REQUIRE(pos.getRow() == 2);
    }
    SECTION("testGetColumn case zero")
    {
        g18::Position pos (2, 0);
        REQUIRE(pos.getColumn() == 0);
    }
    SECTION("testGetColumn case neg")
    {
        g18::Position pos (0, -52);
        REQUIRE(pos.getColumn() == -52);
    }
    SECTION("testGetColumn case pos")
    {
        g18::Position pos (2, 53);
        REQUIRE(pos.getColumn() == 53);
    }

    SECTION("testNext case UP")
    {
        g18::Position pos (0, 0);
        g18::Position expResult (-1, 0);
        g18::Position result = pos.next(g18::Direction::UP);
        REQUIRE(result == expResult);
    }
    SECTION("testNext case DOWN")
    {
        g18::Position pos (0, 0);
        g18::Position expResult (1, 0);
        g18::Position result = pos.next(g18::Direction::DOWN);
        REQUIRE(result == expResult);
    }
    SECTION("testNext case LEFT")
    {
        g18::Position pos (0, 0);
        g18::Position expResult (0, -1);
        g18::Position result = pos.next(g18::Direction::LEFT);
        REQUIRE(result == expResult);
    }
    SECTION("testNext case RIGHT")
    {
        g18::Position pos (0, 0);
        g18::Position expResult (0, 1);
        g18::Position result = pos.next(g18::Direction::RIGHT);
        REQUIRE(result == expResult);
    }
    SECTION("testNext case UP_LEFT")
    {
        g18::Position pos (0, 0);
        g18::Position expResult (-1, -1);
        g18::Position result = pos.next(g18::Direction::UP_LEFT);
        REQUIRE(result == expResult);
    }
    SECTION("testNext case UP_RIGHT")
    {
        g18::Position pos (0, 0);
        g18::Position expResult (-1, 1);
        g18::Position result = pos.next(g18::Direction::UP_RIGHT);
        REQUIRE(result == expResult);
    }
    SECTION("testNext case DOWN_LEFT")
    {
        g18::Position pos (0, 0);
        g18::Position expResult (1, -1);
        g18::Position result = pos.next(g18::Direction::DOWN_LEFT);
        REQUIRE(result == expResult);
    }
    SECTION("testNext case DOWN_RIGHT")
    {
        g18::Position pos (0, 0);
        g18::Position expResult (1, 1);
        g18::Position result = pos.next(g18::Direction::DOWN_RIGHT);
        REQUIRE(result == expResult);
    }

    SECTION("testEquals when compared to itself")
    {
        g18::Position p1 (0, 0);
        REQUIRE(p1 == p1);
    }
    SECTION("testEquals case true")
    {
        g18::Position p1 (0, 0);
        g18::Position p2 (0, 0);
        REQUIRE(p1 == p2);
    }
    SECTION("testEquals case false when different row")
    {
        g18::Position p1 (0, 0);
        g18::Position p2 (-1, 0);
        REQUIRE_FALSE(p1 == p2);
    }
    SECTION("testEquals case false when different column")
    {
        g18::Position p1 (0, 81);
        g18::Position p2 (0, 0);
        REQUIRE_FALSE(p1 == p2);
    }
    SECTION("testEquals case false when both different")
    {
        g18::Position p1 (71, 43);
        g18::Position p2 (21, 0);
        REQUIRE_FALSE(p1 == p2);
    }
}

TEST_CASE("Testing Piece")
{
    SECTION("testGetHasBall case false")
    {
        g18::Piece piece (g18::PlayerColor::BLACK, false);
        REQUIRE(piece.getHasBall() == false);
    }
    SECTION("testGetHasBall case true")
    {
        g18::Piece piece (g18::PlayerColor::BLACK, true);
        REQUIRE(piece.getHasBall() == true);
    }

    SECTION("testGetColor case BLACK")
    {
        g18::Piece piece (g18::PlayerColor::BLACK, true);
        REQUIRE(piece.getColor() == g18::PlayerColor::BLACK);
    }
    SECTION("testGetColor case WHITE")
    {
        g18::Piece piece (g18::PlayerColor::WHITE, true);
        REQUIRE(piece.getColor() == g18::PlayerColor::WHITE);
    }

    SECTION("testPutBall case has no ball")
    {
        g18::Piece piece (g18::PlayerColor::BLACK, false);
        piece.putBall();
        REQUIRE(piece.getHasBall() == true);
    }

    SECTION("testPutBall case has ball")
    {
        g18::Piece piece (g18::PlayerColor::BLACK, true);
        REQUIRE_THROWS_AS(piece.putBall(), std::logic_error);
    }

    SECTION("testRemoveBall case has ball")
    {
        g18::Piece piece (g18::PlayerColor::BLACK, true);
        piece.removeBall();
        REQUIRE(piece.getHasBall() == false);
    }

    SECTION("testRemoveBall case has no ball")
    {
        g18::Piece piece (g18::PlayerColor::BLACK, false);
        REQUIRE_THROWS_AS(piece.removeBall(), std::logic_error);
    }

    SECTION("testEquals when compared to itself")
    {
        g18::Piece p1 (g18::PlayerColor::BLACK, true);
        REQUIRE(p1 == p1);
    }
    SECTION("testEquals case true")
    {
        g18::Piece p1 (g18::PlayerColor::BLACK, true);
        g18::Piece p2 (g18::PlayerColor::BLACK, true);
        REQUIRE(p1 == p2);
    }
    SECTION("testEquals case false when other color")
    {
        g18::Piece p1 (g18::PlayerColor::BLACK, true);
        g18::Piece p2 (g18::PlayerColor::WHITE, true);
        REQUIRE_FALSE(p1 == p2);
    }
    SECTION("testEquals case false when has not ball")
    {
        g18::Piece p1 (g18::PlayerColor::BLACK, true);
        g18::Piece p2 (g18::PlayerColor::BLACK, false);
        REQUIRE_FALSE(p1 == p2);
    }
    SECTION("testEquals case false when both different")
    {
        g18::Piece p1 (g18::PlayerColor::BLACK, true);
        g18::Piece p2 (g18::PlayerColor::WHITE, false);
        REQUIRE_FALSE(p1 == p2);
    }
}

TEST_CASE("Testing Direction")
{
    SECTION("testGetRow case UP")
    {
        g18::Direction dir = g18::Direction::UP;
        dir.getRow();
        REQUIRE(dir.getRow() == -1);
    }
    SECTION("testGetColumn case UP")
    {
        g18::Direction dir = g18::Direction::UP;
        REQUIRE(dir.getColumn() == 0);
    }
    SECTION("testGetRow case DOWN")
    {
        g18::Direction dir = g18::Direction::DOWN;
        REQUIRE(dir.getRow() == 1);
    }
    SECTION("testGetColumn case DOWN")
    {
        g18::Direction dir = g18::Direction::DOWN;
        REQUIRE(dir.getColumn() == 0);
    }
    SECTION("testGetRow case LEFT")
    {
        g18::Direction dir = g18::Direction::LEFT;
        REQUIRE(dir.getRow() == 0);
    }
    SECTION("testGetColumn case LEFT")
    {
        g18::Direction dir = g18::Direction::LEFT;
        REQUIRE(dir.getColumn() == -1);
    }
    SECTION("testGetRow case RIGHT")
    {
        g18::Direction dir = g18::Direction::RIGHT;
        REQUIRE(dir.getRow() == 0);
    }
    SECTION("testGetColumn case RIGHT")
    {
        g18::Direction dir = g18::Direction::RIGHT;
        REQUIRE(dir.getColumn() == 1);
    }
    SECTION("testGetRow case UP_LEFT")
    {
        g18::Direction dir = g18::Direction::UP_LEFT;
        REQUIRE(dir.getRow() == -1);
    }
    SECTION("testGetColumn case UP_LEFT")
    {
        g18::Direction dir = g18::Direction::UP_LEFT;
        REQUIRE(dir.getColumn() == -1);
    }
    SECTION("testGetRow case DOWN_LEFT")
    {
        g18::Direction dir = g18::Direction::DOWN_LEFT;
        REQUIRE(dir.getRow() == 1);
    }
    SECTION("testGetColumn case DOWN_LEFT")
    {
        g18::Direction dir = g18::Direction::DOWN_LEFT;
        REQUIRE(dir.getColumn() == -1);
    }
    SECTION("testGetRow case DOWN_RIGHT")
    {
        g18::Direction dir = g18::Direction::DOWN_RIGHT;
        REQUIRE(dir.getRow() == 1);
    }
    SECTION("testGetColumn case DOWN_RIGHT")
    {
        g18::Direction dir = g18::Direction::DOWN_RIGHT;
        REQUIRE(dir.getColumn() == 1);
    }

    SECTION("testEquals when compared to itself")
    {
        g18::Direction dir1 = g18::Direction::UP;
        REQUIRE(dir1 == dir1);
    }
    SECTION("testEquals case true")
    {
        g18::Direction dir1 = g18::Direction::UP;
        g18::Direction dir2 = g18::Direction::UP;
        REQUIRE(dir1 == dir2);
    }
    SECTION("testEquals case false")
    {
        g18::Direction dir1 = g18::Direction::UP;
        g18::Direction dir2 = g18::Direction::DOWN;
        REQUIRE_FALSE(dir1 == dir2);
    }
}

TEST_CASE("Testing Move")
{
    SECTION("testGetPiece")
    {
        g18::Move move(g18::Piece(g18::PlayerColor::BLACK, true),
                       g18::Position(0, 0), g18::Position(0, 1));
        g18::Piece expected(g18::PlayerColor::BLACK, true);
        REQUIRE(move.getPiece() == expected);
    }

    SECTION("testGetStart")
    {
        g18::Move move(g18::Piece(g18::PlayerColor::BLACK, true),
                       g18::Position(0, 0), g18::Position(0, 1));
        g18::Position expected(0, 0);
        REQUIRE(move.getStart() == expected);
    }

    SECTION("testGetEnd")
    {
        g18::Move move(g18::Piece(g18::PlayerColor::BLACK, true),
                       g18::Position(0, 0), g18::Position(0, 1));
        g18::Position expected(0, 1);
        REQUIRE(move.getEnd() == expected);
    }

    SECTION("testEquals when compared to itself")
    {
        g18::Move m1(g18::Piece(g18::PlayerColor::BLACK, true),
                     g18::Position(0, 0), g18::Position(0, 1));
        REQUIRE(m1 == m1);
    }

    SECTION("testEquals case true")
    {
        g18::Move m1(g18::Piece(g18::PlayerColor::BLACK, true),
                     g18::Position(0, 0), g18::Position(0, 1));
        g18::Move m2(g18::Piece(g18::PlayerColor::BLACK, true),
                     g18::Position(0, 0), g18::Position(0, 1));
        REQUIRE(m1 == m2);
    }

    SECTION("testEquals case false when different piece")
    {
        g18::Move m1(g18::Piece(g18::PlayerColor::WHITE, true),
                     g18::Position(0, 0), g18::Position(0, 1));
        g18::Move m2(g18::Piece(g18::PlayerColor::BLACK, true),
                     g18::Position(0, 0), g18::Position(0, 1));
        REQUIRE_FALSE(m1 == m2);
    }

    SECTION("testEquals case false when different start position")
    {
        g18::Move m1(g18::Piece(g18::PlayerColor::BLACK, true),
                     g18::Position(0, 1), g18::Position(0, 1));
        g18::Move m2(g18::Piece(g18::PlayerColor::BLACK, true),
                     g18::Position(0, 0), g18::Position(0, 1));
        REQUIRE_FALSE(m1 == m2);
    }

    SECTION("testEquals case false when different end position")
    {
        g18::Move m1(g18::Piece(g18::PlayerColor::BLACK, true),
                     g18::Position(0, 0), g18::Position(1, 1));
        g18::Move m2(g18::Piece(g18::PlayerColor::BLACK, true),
                     g18::Position(0, 0), g18::Position(0, 1));
        REQUIRE_FALSE(m1 == m2);
    }
}

TEST_CASE("Testing Square")
{
    SECTION("testGetPiece case when empty")
    {
        g18::Square squ;
        std::optional<g18::Piece> op = squ.getPiece();
        REQUIRE_FALSE(op); /* Si l'objet est effectivement non
                            rempli, il devrait renvoyer FALSE en tant que booléen */
    }
    SECTION("testGetPiece case when filled")
    {
        g18::Square squ;
        squ.put(g18::Piece (g18::PlayerColor::BLACK, false));
        std::optional<g18::Piece> op(g18::Piece (g18::PlayerColor::BLACK,
                                     false) );
        REQUIRE(op == squ.getPiece());
    }

    SECTION("testPut case when empty")
    {
        g18::Square squ;
        squ.put(g18::Piece (g18::PlayerColor::BLACK, false));
        REQUIRE(squ.getPiece() == g18::Piece (g18::PlayerColor::BLACK,
                                              false));
    }
    SECTION("testPut case when filled")
    {
        g18::Square squ;
        squ.put(g18::Piece (g18::PlayerColor::BLACK, false));
        REQUIRE_THROWS_AS(squ.put(g18::Piece (g18::PlayerColor::BLACK,
                                              false)), std::logic_error);
    }

    SECTION("testIsFree case true when empty")
    {
        g18::Square squ;
        REQUIRE(squ.isFree());
    }
    SECTION("testIsFree case false when filled")
    {
        g18::Square squ;
        squ.put(g18::Piece (g18::PlayerColor::BLACK, false));
        REQUIRE_FALSE(squ.isFree());
    }

    SECTION("testHasColor case false when empty")
    {
        g18::Square squ;
        REQUIRE_FALSE(squ.hasColor(g18::PlayerColor::BLACK));
    }
    SECTION("testHasColor case true when black")
    {
        g18::Square squ;
        squ.put(g18::Piece (g18::PlayerColor::BLACK, false));
        REQUIRE(squ.hasColor(g18::PlayerColor::BLACK));
    }
    SECTION("testHasColor case true when white")
    {
        g18::Square squ;
        squ.put(g18::Piece (g18::PlayerColor::WHITE, false));
        REQUIRE(squ.hasColor(g18::PlayerColor::WHITE));
    }

    SECTION("testRemove when empty")
    {
        g18::Square squ;
        REQUIRE_THROWS_AS(squ.remove(), std::logic_error);
    }
    SECTION("testRemove when filled")
    {
        g18::Square squ;
        squ.put(g18::Piece (g18::PlayerColor::BLACK, false));
        REQUIRE(squ.getPiece());
        squ.remove();
        REQUIRE_FALSE(squ.getPiece());
    }

    SECTION("testEquals case true when compared to itself")
    {
        g18::Square squ1;
        REQUIRE(squ1 == squ1);
    }
    SECTION("testEquals case true when both are filled and same")
    {
        g18::Square squ1;
        g18::Square squ2;
        squ1.put(g18::Piece (g18::PlayerColor::BLACK, false));
        squ2.put(g18::Piece (g18::PlayerColor::BLACK, false));
        REQUIRE(squ1 == squ2);
    }
    SECTION("testEquals case true when both are empty")
    {
        g18::Square squ1;
        g18::Square squ2;
        REQUIRE(squ1 == squ2);
    }
    SECTION("testEquals case false when one is empty and not the other")
    {
        g18::Square squ1;
        g18::Square squ2;
        squ1.put(g18::Piece (g18::PlayerColor::BLACK, false));
        REQUIRE_FALSE(squ1 == squ2);
    }
    SECTION("testEquals case false when both are filled but different")
    {
        g18::Square squ1;
        g18::Square squ2;
        squ1.put(g18::Piece (g18::PlayerColor::BLACK, false));
        squ2.put(g18::Piece (g18::PlayerColor::WHITE, false));
        REQUIRE_FALSE(squ1 == squ2);
    }

}

TEST_CASE("Testing Board")
{
    SECTION("testConstructor case when size is negative")
    {
        REQUIRE_THROWS_AS(g18::Board board(-5), std::logic_error);
    }
    SECTION("testConstructor case when size is zero")
    {
        REQUIRE_THROWS_AS(g18::Board board(0), std::logic_error);
    }
    SECTION("testConstructor case when size is positive")
    {
        /* Difficile de visualiser/comparer avec les attributs privés, les tests
         des autres méthodes seront plus pertinents. */
        g18::Board board(5);
    }
    SECTION("testConstructor case when size is huge")
    {
        g18::Board board(5000);
    }

    SECTION("testGetSize")
    {
        g18::Board board(5);
        REQUIRE(board.getSize() == 5);
    }

    SECTION("testIsInside case when corner UpLeft")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(0, 0)));
    }
    SECTION("testIsInside case when corner UpRight")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(0, 7)));
    }
    SECTION("testIsInside case when corner DownLeft")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(7, 0)));
    }
    SECTION("testIsInside case when corner DownRight")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(7, 7)));
    }
    SECTION("testIsInside case when top boundary")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(0, 1)));
    }
    SECTION("testIsInside case when bottom boundary")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(7, 2)));
    }
    SECTION("testIsInside case when left boundary")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(3, 0)));
    }
    SECTION("testIsInside case when right boundary")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(2, 7)));
    }
    SECTION("testIsInside case when outside top boundary")
    {
        g18::Board board(8);
        REQUIRE_FALSE(board.isInside(g18::Position(-1, 2)));
    }
    SECTION("testIsInside case when outside bottom boundary")
    {
        g18::Board board(8);
        REQUIRE_FALSE(board.isInside(g18::Position(8, 2)));
    }
    SECTION("testIsInside case when outside left boundary")
    {
        g18::Board board(8);
        REQUIRE_FALSE(board.isInside(g18::Position(1, -1)));
    }
    SECTION("testIsInside case when outside right boundary")
    {
        g18::Board board(8);
        REQUIRE_FALSE(board.isInside(g18::Position(1, 8)));
    }
    SECTION("testIsInside case when inside")
    {
        g18::Board board(8);
        REQUIRE(board.isInside(g18::Position(3, 2)));
    }

    SECTION("testGetSquare case when square is filled")
    {
        g18::Board board(8);
        g18::Position pos(0, 0);
        g18::Square result;
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), pos);
        result.put(g18::Piece(g18::PlayerColor::BLACK, false));
        REQUIRE(board.getSquare(pos) == result);
    }
    SECTION("testGetSquare case when square is empty")
    {
        g18::Board board(8);
        g18::Position pos(3, 5);
        g18::Square result;
        REQUIRE(board.getSquare(pos) == result);
    }
    SECTION("testGetSquare case when position is outside")
    {
        g18::Board board(8);
        g18::Position pos(-1, 5);
        g18::Square result;
        REQUIRE_THROWS_AS(board.put(g18::Piece(g18::PlayerColor::BLACK), pos),
                          std::logic_error);
    }

    SECTION("testPut case when one piece")
    {
        // Identique à getSquare, l'un s'utilisant dans l'autre pour les tests.
        // Le déboggeur a été utilisé pour visualiser le contenu du plateau.
        g18::Board board(8);
        g18::Position pos(1, 1);
        g18::Square result;
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), pos);
        result.put(g18::Piece(g18::PlayerColor::BLACK, false));
        REQUIRE(board.getSquare(pos) == result);
    }
    SECTION("testPut case when position already occupied")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), pos);
        REQUIRE_THROWS_AS(board.put(g18::Piece(g18::PlayerColor::BLACK,
                                               false), pos), std::logic_error);
    }
    SECTION("testPut case when position outside")
    {
        g18::Board board(8);
        g18::Position pos(-1, 1);
        REQUIRE_THROWS_AS(board.put(g18::Piece(g18::PlayerColor::BLACK,
                                               false), pos), std::logic_error);
    }

    SECTION("testRemove case when is filled")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), pos);
        REQUIRE(board.getSquare(pos).getPiece());
        board.remove(pos);
        REQUIRE_FALSE(board.getSquare(pos).getPiece());
    }
    SECTION("testRemove case when is empty")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        REQUIRE_THROWS_AS(board.remove(pos), std::logic_error);
    }
    SECTION("testRemove case when position outside")
    {
        g18::Board board(8);
        g18::Position pos(-1, 1);
        REQUIRE_THROWS_AS(board.remove(pos), std::logic_error);
    }

    SECTION("testIsFree case when is free")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        REQUIRE(board.isFree(pos));
    }
    SECTION("testIsFree case when is filled")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), pos);
        REQUIRE_FALSE(board.isFree(pos));
    }
    SECTION("testIsFree case when position outside")
    {
        g18::Board board(8);
        g18::Position pos(-1, 1);
        REQUIRE_THROWS_AS(board.isFree(pos), std::logic_error);
    }

    SECTION("testHasColor case when same color")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), pos);
        REQUIRE(board.hasColor(pos, g18::PlayerColor::BLACK));
    }
    SECTION("testHasColor case when different color")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        board.put(g18::Piece(g18::PlayerColor::WHITE, false), pos);
        REQUIRE_FALSE(board.hasColor(pos, g18::PlayerColor::BLACK));
    }
    SECTION("testHasColor case when square is empty")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        REQUIRE_FALSE(board.hasColor(pos, g18::PlayerColor::BLACK));
    }
    SECTION("testHasColor case when position outside")
    {
        g18::Board board(8);
        g18::Position pos(-1, 1);
        REQUIRE_THROWS_AS(board.hasColor(pos, g18::PlayerColor::BLACK),
                          std::logic_error);
    }

    SECTION("testGetPiece case when square is filled")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        g18::Piece result(g18::PlayerColor::WHITE, true);
        board.put(g18::Piece(g18::PlayerColor::WHITE, true), pos);
        REQUIRE(board.getPiece(pos) == result);
    }
    SECTION("testGetPiece case when square is empty")
    {
        g18::Board board(8);
        g18::Position pos(1, 1);
        REQUIRE_FALSE(board.getPiece(pos));
    }
    SECTION("testGetPiece case when position outside")
    {
        g18::Board board(8);
        g18::Position pos(-1, 1);
        REQUIRE_THROWS_AS(board.getPiece(pos), std::logic_error);
    }

    SECTION("testGetTakenSquare when empty board")
    {
        g18::Board board(8);
        std::vector<g18::Position> result;
        REQUIRE(board.getTakenSquare(g18::Player(g18::PlayerColor::BLACK)) ==
                result);
    }
    SECTION("testGetTakenSquare when opponent pieces only")
    {
        g18::Board board(8);
        std::vector<g18::Position> result;
        board.put(g18::Piece(g18::PlayerColor::WHITE, false), g18::Position(1,
                  1));
        board.put(g18::Piece(g18::PlayerColor::WHITE, false), g18::Position(3,
                  4));
        board.put(g18::Piece(g18::PlayerColor::WHITE, false), g18::Position(0,
                  5));
        REQUIRE(board.getTakenSquare(g18::Player(g18::PlayerColor::BLACK)) ==
                result);
    }
    SECTION("testGetTakenSquare when both pieces on board")
    {
        g18::Board board(8);
        std::vector<g18::Position> result;
        board.put(g18::Piece(g18::PlayerColor::WHITE, false), g18::Position(1,
                  1));
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), g18::Position(3,
                  4));
        board.put(g18::Piece(g18::PlayerColor::WHITE, false), g18::Position(0,
                  5));
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), g18::Position(6,
                  5));
        result.push_back(g18::Position(3, 4));
        result.push_back(g18::Position(6, 5));
        REQUIRE(board.getTakenSquare(g18::Player(g18::PlayerColor::BLACK)) ==
                result);
    }
    SECTION("testGetTakenSquare when pieces on corners")
    {
        g18::Board board(8);
        std::vector<g18::Position> result;
        board.put(g18::Piece(g18::PlayerColor::WHITE, false), g18::Position(0,
                  0));
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), g18::Position(5,
                  4));
        board.put(g18::Piece(g18::PlayerColor::BLACK, false), g18::Position(0,
                  5));
        board.put(g18::Piece(g18::PlayerColor::WHITE, false), g18::Position(7,
                  7));
        result.push_back(g18::Position(0, 0));
        result.push_back(g18::Position(7, 7));
        REQUIRE(board.getTakenSquare(g18::Player(g18::PlayerColor::WHITE)) ==
                result);
    }

    SECTION("testEquals case true when compared to itself")
    {
        g18::Board board(8);
        REQUIRE(board == board);
    }
    SECTION("testEquals case true when both are filled the same way")
    {
        g18::Board board1(8);
        g18::Board board2(8);
        g18::Position pos(0, 0);
        board1.put(g18::Piece (g18::PlayerColor::BLACK, false), pos);
        board2.put(g18::Piece (g18::PlayerColor::BLACK, false), pos);
        REQUIRE(board1 == board2);
    }
    SECTION("testEquals case true when both are empty")
    {
        g18::Board board1(8);
        g18::Board board2(8);
        REQUIRE(board1 == board2);
    }
    SECTION("testEquals case false when different sizes")
    {
        g18::Board board1(8);
        g18::Board board2(7);
        REQUIRE_FALSE(board1 == board2);
    }
    SECTION("testEquals case false when different content")
    {
        g18::Board board1(8);
        g18::Board board2(8);
        g18::Position pos(0, 0);
        board1.put(g18::Piece (g18::PlayerColor::BLACK, false), pos);
        board2.put(g18::Piece (g18::PlayerColor::BLACK, true), pos);
        REQUIRE_FALSE(board1 == board2);
    }
}

TEST_CASE("Testing Game")
{
    SECTION("testGetCurrent when game initialized")
    {
        g18::Game game;
        game.start(5, false);
        g18::Player expected (g18::PlayerColor::BLACK);
        REQUIRE(game.getCurrent() == expected);
    }
    SECTION("testGetBoard when game initialized with no var and size 5")
    {
        g18::Game game;
        game.start(5, false);
        g18::Board expected (5);
        expected.put(g18::Piece(g18::PlayerColor::WHITE, false),
                     g18::Position(0,
                                   0));
        expected.put(g18::Piece(g18::PlayerColor::WHITE, false),
                     g18::Position(0,
                                   1));
        expected.put(g18::Piece(g18::PlayerColor::WHITE, false),
                     g18::Position(0, 2));
        expected.put(g18::Piece(g18::PlayerColor::WHITE, false),
                     g18::Position(0,
                                   3));
        expected.put(g18::Piece(g18::PlayerColor::WHITE, false),
                     g18::Position(0,
                                   4));
        expected.put(g18::Piece(g18::PlayerColor::BLACK, false),
                     g18::Position(4,
                                   0));
        expected.put(g18::Piece(g18::PlayerColor::BLACK, false),
                     g18::Position(4,
                                   1));
        expected.put(g18::Piece(g18::PlayerColor::BLACK, false),
                     g18::Position(4, 2));
        expected.put(g18::Piece(g18::PlayerColor::BLACK, false),
                     g18::Position(4,
                                   3));
        expected.put(g18::Piece(g18::PlayerColor::BLACK, false),
                     g18::Position(4,
                                   4));
        expected.getPiece(g18::Position(0, 2))->putBall();
        expected.getPiece(g18::Position(4, 2))->putBall();
        REQUIRE(game.getBoard() == expected);
    }
    SECTION("testIsOver when initialized")
    {
        g18::Game game;
        game.start(5, false);
        bool expected = false;
        REQUIRE(game.isOver() == expected);
    }
    SECTION("testIsOver when there is a winner")
    {
        g18::Game game;
        game.start(5, true);
        bool expected = true;
        game.getBoard().getPiece(g18::Position(0, 2))->removeBall();
        game.getBoard().getPiece(g18::Position(4, 1))->putBall();
        bool result = game.isOver();
        REQUIRE(result == expected);
    }
    SECTION("testGetSelected")
    {
        g18::Game game;
        game.start(5, false);
        g18::Piece expected (g18::PlayerColor::BLACK, true);
        game.select(g18::Position(4, 2));
        g18::Piece result = game.getSelected();
        REQUIRE(expected == result);
    }
    SECTION("testGetMoves when initialized and no var (ball)")
    {
        g18::Game game;
        game.start(5, false);
        std::vector<g18::Move> expected;
        expected.push_back(g18::Move(g18::Piece(g18::PlayerColor::BLACK,
                                                true), g18::Position(4, 2), g18::Position(4, 1)));
        expected.push_back(g18::Move(g18::Piece(g18::PlayerColor::BLACK,
                                                true), g18::Position(4, 2), g18::Position(4, 0)));
        expected.push_back(g18::Move(g18::Piece(g18::PlayerColor::BLACK,
                                                true), g18::Position(4, 2), g18::Position(4, 3)));
        expected.push_back(g18::Move(g18::Piece(g18::PlayerColor::BLACK,
                                                true), g18::Position(4, 2), g18::Position(4, 4)));
        game.select(g18::Position(4, 2));
        std::vector<g18::Move> result = game.getMoves();
        REQUIRE(result == expected);
    }
    SECTION("testGetMoves when initialized and no var (movement)")
    {
        g18::Game game;
        game.start(5, false);
        std::vector<g18::Move> expected;
        expected.push_back(g18::Move(g18::Piece(g18::PlayerColor::BLACK,
                                                false), g18::Position(4, 1), g18::Position(3, 1)));
        expected.push_back(g18::Move(g18::Piece(g18::PlayerColor::BLACK,
                                                false), g18::Position(4, 1), g18::Position(2, 1)));
        expected.push_back(g18::Move(g18::Piece(g18::PlayerColor::BLACK,
                                                false), g18::Position(4, 1), g18::Position(3, 0)));
        expected.push_back(g18::Move(g18::Piece(g18::PlayerColor::BLACK,
                                                false), g18::Position(4, 1), g18::Position(3, 2)));

        game.select(g18::Position(4, 1));
        std::vector<g18::Move> result = game.getMoves();
        REQUIRE(result == expected);
    }
    SECTION("testGetMoves when initialized and var (ball)")
    {
        g18::Game game;
        game.start(5, true);
        std::vector<g18::Move> expected;
        game.select(g18::Position(4, 2));
        std::vector<g18::Move> result = game.getMoves();
        REQUIRE(result == expected);
    }
    SECTION("testIsOver when antiJeu")
    {
        g18::Game game;
        game.start(5, false);
        game.getBoard().remove(g18::Position(4, 0));
        game.getBoard().remove(g18::Position(4, 1));
        game.getBoard().remove(g18::Position(4, 3));
        game.getBoard().put(g18::Piece(game.getCurrent().getColor(), false),
                            g18::Position(1, 0));
        game.getBoard().put(g18::Piece(game.getCurrent().getColor(), false),
                            g18::Position(1, 1));
        game.getBoard().put(g18::Piece(game.getCurrent().getColor(), false),
                            g18::Position(1, 3));
        bool expected {true};
        bool result {game.isOver()};
        REQUIRE(result == expected);
    }
    SECTION("testSelect when position is not inside")
    {
        g18::Game game;
        game.start(5, false);
        REQUIRE_THROWS_AS(game.select(g18::Position(5, 5)),
                          std::logic_error);
    }
    SECTION("testSelect when position is free")
    {
        g18::Game game;
        game.start(5, false);
        REQUIRE_THROWS_AS(game.select(g18::Position(2, 4)),
                          std::logic_error);
    }
    SECTION("testSelect when position is not my own")
    {
        g18::Game game;
        game.start(5, false);
        REQUIRE_THROWS_AS(game.select(g18::Position(0, 4)),
                          std::logic_error);
    }
    SECTION("testGetSelected when selected is empty")
    {
        g18::Game game;
        game.start(5, false);
        REQUIRE_THROWS_AS(game.getSelected(),
                          std::logic_error);
    }
    SECTION("testGetMoves when selected is empty")
    {
        g18::Game game;
        game.start(5, false);
        REQUIRE_THROWS_AS(game.getMoves(),
                          std::logic_error);
    }
    SECTION("testMove for a movement of a piece when initialized and no var")
    {
        g18::Game game;
        game.start(5, false);
        g18::Move move {g18::Piece(g18::PlayerColor::BLACK, false), g18::Position(4, 1), g18::Position(2, 1)};
        g18::Board expected = game.getBoard();
        expected.remove(g18::Position(4, 1));
        expected.put(g18::Piece(g18::PlayerColor::BLACK, false),
                     g18::Position(2, 1));
        game.select(g18::Position(4, 1));
        game.move(move);
        REQUIRE(game.getBoard() == expected);
    }
    SECTION("testMove for a movement of a ball when initialized and no var")
    {
        g18::Game game;
        game.start(5, false);
        g18::Move move {g18::Piece(g18::PlayerColor::BLACK, true), g18::Position(4, 2), g18::Position(4, 0)};
        g18::Board expected = game.getBoard();
        expected.getPiece(g18::Position(4, 2))->removeBall();
        expected.getPiece(g18::Position(4, 0))->putBall();
        game.select(g18::Position(4, 2));
        game.move(move);
        REQUIRE(game.getBoard() == expected);
    }
    SECTION("testMove when the movement is not correct")
    {
        g18::Game game;
        game.start(5, false);
        g18::Move move {g18::Piece(g18::PlayerColor::BLACK, true), g18::Position(4, 2), g18::Position(3, 0)};
        g18::Board expected = game.getBoard();
        game.select(g18::Position(4, 2));
        REQUIRE_THROWS_AS(game.move(move), std::logic_error);
    }
    SECTION("testSkipTurn when nbMove is 0")
    {
        g18::Game game;
        game.start(5, false);
        g18::Move move {g18::Piece(g18::PlayerColor::BLACK, false), g18::Position(4, 1), g18::Position(2, 1)};
        game.select(g18::Position(4, 1));
        game.move(move);
        game.skipTurn();
        g18::Player expected (g18::PlayerColor::WHITE);
        REQUIRE(game.getCurrent() == expected);
    }
    SECTION("testSkipTurn when nbPass is 0")
    {
        g18::Game game;
        game.start(5, false);
        g18::Move move {g18::Piece(g18::PlayerColor::BLACK, true), g18::Position(4, 2), g18::Position(4, 0)};
        game.select(g18::Position(4, 2));
        game.move(move);
        game.skipTurn();
        g18::Player expected (g18::PlayerColor::WHITE);
        REQUIRE(game.getCurrent() == expected);
    }
    SECTION("testMove when nbPass is already 0")
    {
        g18::Game game;
        game.start(5, false);
        g18::Move move {g18::Piece(g18::PlayerColor::BLACK, true), g18::Position(4, 2), g18::Position(4, 0)};
        game.select(g18::Position(4, 2));
        game.move(move);
        g18::Move newMove {g18::Piece(g18::PlayerColor::BLACK, true), g18::Position(4, 0), g18::Position(4, 1)
                          };
        REQUIRE_THROWS_AS(game.select(g18::Position(4, 0));
                          , std::logic_error);
    }
    SECTION("testMove when nbMove is already 0")
    {
        g18::Game game;
        game.start(5, false);
        g18::Move move {g18::Piece(g18::PlayerColor::BLACK, false), g18::Position(4, 1), g18::Position(2, 1)};
        game.select(g18::Position(4, 1));
        game.move(move);
        REQUIRE_THROWS_AS(game.select(g18::Position(4, 0));
                          , std::logic_error);
    }
}

