#include "controller/controllerui.h"

g18::ControllerUi::ControllerUi(g18::Game * game, g18::View * view):
    _game{game},
    _view{view}
{
    _game->registerObserver(_view);
}

void g18::ControllerUi::setGame(int size, bool var)
{
    _game->start(size, var);
}
