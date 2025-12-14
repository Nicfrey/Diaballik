#ifndef VIEW_H
#define VIEW_H
#include <string>
#include <vector>
#include "../model/position.h"
#include "../model/move.h"
#include "../model/player.h"
#include "../model/board.h"
#include "../model/observer/observer.h"
#include "../model/game.h"

#define separationSize 50

/*!
 * Espace de nommage du groupe 18
 */
namespace g18
{

class Game;

/*!
 * \brief Permet de gérer l'affichage du jeu. Est observateur de g18::Game.
 * Elle implémente concrètement la classe abstraite nvs::Observer.
 * Elle affichera des informations sur la partie sur le flux de sortie standard std::cout,
 * au fil du déroulement de celle-ci.
 */
class View : public nvs::Observer
{
    /*! \brief Le sujet observé. */
    Game * subject_;

  public :

    /*!
     * \brief Constructeur de View.
     * Il attache l'observateur en cours de construction au g18::Game fourni en argument.
     * En fin de construction, l'observateur se met à jour.
     * \param subject l'adresse de la partie observée.
     */
    explicit View();

    /*!
     * \brief Destructeur de View.
     * Il est nécessaire car lors de la destruction de l'observateur, il doit
     * se détacher du sujet d'observation.
     */
    virtual ~View() override;

    /*!
     * \brief Mise à jour de l'observateur.
     *
     * Si subject est bien l'adresse de la partie observée, l'observateur
     * mets à jour l'affichage en sortie standard. Sinon, il ne se passe rien.
     * \param subject le g18::Game qui notifie un changement d'état.
     */
    virtual void update(const nvs::Subject * subject) override;

    /*!
     * \brief Affiche un message de fin de programme.
     */
    void displayQuit();

    /*!
     * \brief Affiche une erreur.
     * \param msg la chaîne de caractères représentant l'erreur.
     */
    static void displayError(const std::string & msg);

    /*!
     * \brief Affiche la pièce sélectionnée.
     * \param piece une pièce.
     */
    void displaySelected(g18::Piece piece);

    /*!
     * \brief Affiche l'ensemble des mouvements possibles.
     * \param moves une liste de mouvements.
     */
    void displayMoves(std::vector<g18::Move> moves);

    /*!
     * \brief Affiche le nombre de mouvements et passes restants.
     * \param nbMoves le nombre de mouvements restants.
     * \param nbPass le nombre de passes restantes.
     */
    virtual void displayRemainingMoves(int nbMoves, int nbPass);

    /*!
     * \brief Affiche le joueur.
     * \param player un joueur.
     */
    virtual void displayPlayer(g18::Player player);

    /*!
     * \brief Affiche la liste de commandes possibles.
     */
    static void displayHelp();

    /*!
     * \brief Demande au joueur d'entrer une commande et la renvoie sous forme
     * d'un tableau de chaînes de caractères.
     * \return la réponse du joueur découpée en mots.
     */
    static std::vector<std::string> askCommand();

    /*!
     * \brief Affiche le plateau de jeu.
     * \param board le plateau de jeu.
     */
    virtual void displayBoard(g18::Board board);

    /*!
     * \brief Affiche un message de félicitations au joueur donné.
     * \param player un joueur.
     */
    virtual void displayCongratulations(std::optional<g18::Player>player);

    void displayStart();

  private :

    /*!
     * \brief Affiche l'en-tête du plateau de jeu.
     * \param board le plateau de jeu.
     */
    static void displayBoardHeader(g18::Board & board);

    /*!
     * \brief Affiche les contours du plateau de jeu.
     * \param board le plateau de jeu.
     */
    static void displayBoardOutline(g18::Board & board);

    /*!
     * \brief Affiche le corps du plateau de jeu.
     * \param board le plateau de jeu.
     */
    static void displayBoardBody(g18::Board & board);

    /*!
     * \brief Affiche une séquence de nb '-'.
     * \param nb le nombre de '-' désiré.
     */
    static void displaySeparationDash(int nb);

    /*!
     * \brief Renvoie une chaîne de caractères représentant la pièce.
     * \param piece une pièce.
     * \return une chaîne de caractères représentant la pièce.
     */
    static std::string pieceName(g18::Piece piece);

    /*!
     * \brief Renvoie le nom de la couleur sous forme d'une chaîne de caractères.
     * \param color une couleur.
     * \return le nom de la couleur sous forme d'une chaîne de caractères.
     */
    static std::string colorName(g18::PlayerColor color);

    /*!
     * \brief Mets le premier caractère en majuscule.
     * \param string une chaîne de caractères.
     * \return la chaîne de caractères avec une majuscule comme première lettre.
     */
    static std::string capitalize(std::string string);

};
}

#endif // VIEW_H
