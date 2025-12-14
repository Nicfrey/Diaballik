#include "controller.h"
#include <sstream>
#include <regex>

g18::Controller::Controller(g18::Game * game_,
                            g18::View * view_) : game{game_},
    view{view_}
{
}

void g18::Controller::start(int size, bool var)
{
    game->start(size, var);
    view->displayStart();
    gameManager();
}

void g18::Controller::gameManager()
{
    bool gameIsOver = false;

    while (!gameIsOver)
    {
        std::vector<std::string> ans = view->askCommand();

        // ----- VERIFICATION DE LA REPONSE -----
        if (!ans.empty())
        {
            bool commandIsCorrect = false;

            if (ans[0] == "quit")
            {
                view->displayQuit();
                break;
            }

            if (ans[0] == "help")
            {
                commandIsCorrect = true;
                view->displayHelp();
            }

            if (ans[0] == "show")
            {
                commandIsCorrect = true;
                view->displayBoard(game->getBoard());
            }

            if (ans[0] == "moves")
            {
                commandIsCorrect = true;
                movesManager();
            }

            if (ans[0] == "select")
            {
                if (ans.size() == 3 &&
                        std::regex_match(ans[1], std::regex("-?\\d+")) &&
                        std::regex_match(ans[2], std::regex("-?\\d+")))
                {
                    commandIsCorrect = true;
                    selectManager(ans);
                }
            }

            if (ans[0] == "skip")
            {
                commandIsCorrect = true;
                skipManager();
            }

            if (ans[0] == "apply")
            {
                if (ans.size() == 2 &&
                        std::regex_match(ans[1], std::regex("-?\\d+")))
                {
                    commandIsCorrect = true;
                    try
                    {
                        applyManager(ans);
                        gameIsOver = game->isOver();
                    }
                    catch (const std::exception & e)
                    {
                        view->displayError(e.what());
                    }
                }
            }

            // ----- VERIFICATION DE FIN DE TOUR -----

            if (!commandIsCorrect)
            {
                view->displayError("la commande est incomplete/incorrecte.");
            }

            if (gameIsOver)
            {
                gameOverManager();
            }
        }
    }
}


void g18::Controller::movesManager()
{
    try
    {
        view->displayMoves(game->getMoves());
    }
    catch (const std::exception & e)
    {
        view->displayError(e.what());
    }
}

void g18::Controller::selectManager(std::vector<std::string> ans)
{
    int row = stoi(ans[1]) - 1;
    int column = stoi(ans[2]) - 1;
    try
    {
        game->select(g18::Position(row, column));
        view->displaySelected(game->getSelected());
    }
    catch (const std::exception & e)
    {
        view->displayError(e.what());
    }
}

void g18::Controller::skipManager()
{
    try
    {
        game->skipTurn();
    }
    catch (const std::exception & e)
    {
        view->displayError(e.what());
    }

}

void g18::Controller::applyManager(std::vector<std::string> ans)
{

    int index = stoi(ans[1]);
    std::vector<Move> moves = game->getMoves();
    testIndexWithin(index, moves);
    game->move(moves[static_cast<size_t>(index)]);
}

void g18::Controller::gameOverManager()
{
    view->displayCongratulations(game->getWinner());
}

void g18::Controller::testIndexWithin(int index,
                                      std::vector<g18::Move> list)
{
    if (index < 0 || static_cast<size_t>(index) >= list.size())
    {
        throw std::logic_error("le mouvement selectionne n'existe pas.");
    }

}
