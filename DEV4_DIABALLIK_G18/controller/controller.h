#ifndef CONTROLLER_H
#define CONTROLLER_H
#include "../model/game.h"
#include "../view/view.h"

/*!
 * Espace de nommage du groupe 18
 */
namespace g18

{
/*!
 * \brief Le contrôleur gère la logique concernant les actions effectués par les joueurs.
 */
class Controller
{
  public :

    /*!
     * \brief Constructeur du contrôleur.
     * \param game_ la partie en cours.
     * \param view_ la vue du jeu.
     */
    Controller(g18::Game * game_, g18::View * view_);

    /*!
     * \brief Débute la partie.
     */
    void start(int, bool);

  private :

    /*!
     * \brief La partie en cours.
     */
    g18::Game * game;

    /*!
     * \brief La vue du jeu.
     */
    g18::View * view;

    /*!
     * \brief Gère le déroulement de la partie.
     */
    void gameManager();

    /*!
     * \brief Gère le programme quand "moves" est sélectionné.
     */
    void movesManager();

    /*!
     * \brief Gère le programme quand "select" est sélectionné.
     * \param ans la commande de l'utilisateur découpée en mots.
     */
    void selectManager(std::vector<std::string> ans);

    /*!
     * \brief Gère le programme quand "skip" est sélectionné.
     */
    void skipManager();

    /*!
     * \brief Gère le programme quand "apply" est sélectionné.
     * \param ans la commande de l'utilisateur découpée en mots.
     */
    void applyManager(std::vector<std::string> ans);

    /*!
     * \brief Gère le programme quand la partie est terminée.
     */
    void gameOverManager();

    /*!
     * \brief Vérifie si l'index en paramètre est bien l'index d'un des éléments de la liste.
     * \param index un numéro d'index.
     * \param list une liste de mouvements.
     */
    static void testIndexWithin(int index, std::vector<g18::Move> list);

  protected:
    Controller() = default;
};
}
#endif // CONTROLLER_H
