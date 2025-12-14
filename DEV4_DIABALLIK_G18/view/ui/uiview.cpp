#include "view/ui/uiview.h"

g18::UiView::UiView()
{
    _game = new g18::Game();
    _ctrl = new g18::ControllerUi(_game, this);
    _gamegui = new gameGUI();
    _beginDialog = new introGUI();
    displayBegin();
    initializeBoard();
}

void g18::UiView::start()
{
    g18::UiView::displayBegin();
    initializeBoard();
}

g18::UiView::~UiView()
{
    delete _game;
    delete _ctrl;
    delete _gamegui;
    delete _endgui;
}

void g18::UiView::displayBegin()
{
    _beginDialog->show();
    _beginDialog->exec();
    _ctrl->setGame(_beginDialog->getSize(), _beginDialog->getVar());
}

void g18::UiView::displayGame()
{
    _gamegui->setGame(_game);
    if (_game->isOver())
    {
        g18::UiView::displayGameBoard();
        g18::UiView::displayPlayer(_game->getCurrent());
        g18::UiView::displayRemainingMoves(_game->getNbMove(),
                                           _game->getNbPass());
        g18::UiView::displayCongratulations(_game->getWinner());
        if (_endgui->getRetryChoice())
        {
            _gamegui->close();
            start();
        }
        else
        {
            exit(1);
        }
    }
    else
    {
        g18::UiView::displayGameBoard();
        g18::UiView::displayPlayer(_game->getCurrent());
        g18::UiView::displayRemainingMoves(_game->getNbMove(),
                                           _game->getNbPass());
    }
}

void g18::UiView::displayGameBoard()
{
    _gamegui->updateBoard();
}

void g18::UiView::displayPlayer(g18::Player player)
{
    _gamegui->setCurrentPlayer(player);
}

void g18::UiView::displayRemainingMoves(int nbMoves, int nbPass)
{
    _gamegui->setNbMoves(nbMoves);
    _gamegui->setNbPass(nbPass);
}


void g18::UiView::displayCongratulations(std::optional<g18::Player>
        player)
{
    _endgui = new endGUI(player);
    _endgui->start();
}

void g18::UiView::initializeBoard()
{
    _gamegui->initializeLog();
    _gamegui->show();
    g18::UiView::update(_game);
}

void g18::UiView::update(const nvs::Subject * subject)
{
    const g18::Game * game;
    game = static_cast<const g18::Game *>(subject);
    _game = const_cast<g18::Game *>(game);
    g18::UiView::displayGame();
}
