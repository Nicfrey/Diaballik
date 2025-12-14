#ifndef CONTROLLERUI_H
#define CONTROLLERUI_H
#include "controller.h"

/*!
 * Espace de nommage du groupe 18
 */
namespace g18
{

/*!
 * \brief Controlleur de la partie graphique de Diaballik
 */
class ControllerUi : public g18::Controller
{
  public:

    /*!
     * \brief Constructeur de la classe ControllerUi
     */
    ControllerUi(g18::Game *, g18::View *);

    /*!
     * \brief Fonction qui initialize le jeu
     * Elle détermine la taille du plateau et si on joue avec ou sans la variante
     * \param size la taille du plateau de jeu
     * \param var bool qui détermine si on joue en variante ou non
     */
    void setGame(int size, bool var);

  private:

    /*!
     * \brief Pointeur représentant les règles du jeu
     */
    g18::Game * _game;

    /*!
     * \brief Pointeur représentant la partie visuelle du jeu
     */
    g18::View * _view;
};
}

#endif // CONTROLLERUI_H
