#ifndef GAME_H
#define GAME_H
#include "board.h"
#include "move.h"
#include "observer/subject.h"

#define NBMOVE 2;
#define NBPASS 1;

/*!
 * Espace de nommage du groupe 18
 */
namespace g18
{

/*!
 * \brief Permet de gérer toutes les règles du jeu Diaballik.
 */
class Game : public nvs::Subject
{

  public:
    /*!
     * \brief Constructeur de la classe Game.
     * \param size la taille du plateau de jeu.
     * \param var vrai si on joue en mode variante, sinon faux.
     */
    Game();

    /*!
     * \brief Getter de current.
     * \return le joueur courant.
     */
    g18::Player & getCurrent();

    /*!
     * \brief Getter de board.
     * \return le plateau du jeu.
     */
    g18::Board & getBoard();

    /*!
     * \brief Getter de nbPass.
     * \return nbPass la valeur de nbPass.
     */
    int getNbPass() const;

    /*!
     * \brief Getter de nbMove.
     * \return nbMove la valeur de nbMove.
     */
    int getNbMove() const;

    /*!
    * \brief Renvoie la pièce à la position sélectionnée, si elle existe.
    * \throw logic_error s'il n'y a pas de position sélectionnée.
    * \return selected la pièce à la position sélectionnée.
    */
    g18::Piece getSelected();

    /*!
    * \brief Getter de selected.
    * \return la valeur de selected.
    */
    std::optional<g18::Position> getSelectedPosition();

    /*!
     * \brief Vérifie si la partie possède tout ce qui est nécessaire pour bien commencer.
     * \throw logic_error si la partie ne peut commencer en l'état.
     */
    void start(int size, bool var);

    /*!
     * \brief Vérifie si la partie est terminée ou non.
     * \return vrai si il y a anti-jeu ou si il y a un gagnant, sinon faux.
     */
    bool isOver();

    /*!
     * \brief Permet de sélectionner une position dans le tableau où se trouve une pièce.
     * \param position la position à laquelle on veut sélectionner une pièce.
     * \throw logic_error si la position ne peut être sélectionnée (pas sur plateau, pas de pièces dessus, n'appartient pas au joueur, plus assez de mouvements/passes).
     */
    void select(g18::Position position);

    /*!
     * \brief Désélectionne la position choisie.
     */
    void unselect();

    /*!
     * \brief Retourne la liste de mouvement qu'il est possible de faire avec la pièce sélectionné.
     * \throw logic_error s'il n'y a pas de position sélectionnée.
     * \return une liste de mouvement possible.
     */
    std::vector<g18::Move> getMoves();

    /*!
     * \brief Applique le mouvement donné en paramètre sur le plateau.
     * \param move le mouvement du joueur.
     */
    void move(g18::Move & move);

    /*!
     * \brief Donne le vainqueur de la partie.
     * \return current s'il y a anti-jeu, opponent si la pièce avec support se retrouve dans le camp adverse, sinon un optional vide.
     */
    std::optional<g18::Player> getWinner();

    /*!
     * \brief Passe le tour des joueur seulement s'ils ont déjà réalisé un mouvement.
     * \throw logic_error si aucun mouvement n'a été fait.
     */
    void skipTurn();

    /*!
     * \brief Vérifie si un des joueurs peut encore faire un mouvement.
     * \return vrai s'il peut encore faire un mouvement, sinon faux.
     */
    bool hasMoves() const;

  private:

    /*!
     * \brief Attribut représentant le plateau du jeu.
     */
    g18::Board board;

    /*!
     * \brief Attribut représentant le joueur courant du tour en cours.
     */
    g18::Player current;

    /*!
     * \brief Attribut représentant le joueur adverse du tour en cours.
     */
    g18::Player opponent;

    /*!
     * \brief Attribut représentant la position que le joueur a sélectionné.
     */
    std::optional<g18::Position> selected;

    /*!
     * \brief Attribut représentant le nombre de déplacement que le joueur courant peut réaliser au cours du tour.
     */
    int nbMove;

    /*!
     * \brief Attribut représentant le nombre de passes que le joueur courant peut réaliser au cours du tour.
     */
    int nbPass;

    /*!
     * \brief Définit la taille du plateau à utiliser.
     * \param size la taille du plateau.
     */
    void setBoard(int size);

    /*!
     * \brief Echange les valeurs des attributs opponent et current entre eux.
     */
    void swapPlayers();

    /*!
     * \brief Vérifie si il y a un état d'anti-jeu.
     * \return vrai si il y a anti-jeu, sinon faux.
     */
    bool checkAntiGame();

    /*!
     * \brief Donne la liste des directions possibles lors d'un déplacement de la balle.
     * \return une liste de direction.
     */
    static std::vector<g18::Direction> listDirecGetMoves();

    /*!
     * \brief Renvoie un joueur si ce dernier a atteint la ligne adverse, sinon rien.
     * \return un joueur si ce dernier a atteint la ligne adverse, sinon rien.
     */
    std::optional<g18::Player> checkLine();

    /*!
     * \brief Fonction qui regarde si il y a une pièce adverse qui colle à la pièce à la position donné en paramètre
     * \return 1 si une pièce adverse colle sinon 0
     */
    int opponentPiece(g18::Position);

    /*!
     * \brief Donne la liste des directions pour faciliter la recherche d'un anti-jeu.
     * \return une liste de directions.
     */
    static std::vector<g18::Direction> listDirecCheckAnti();

    /*!
     * \brief Donne la liste des directions pour faciliter la recherche des mouvement possibles lors d'un déplacement d'une pièce.
     * \return une liste de direction.
     */
    static std::vector<g18::Direction> listDirecGetMovesNbMove();

    /*!
     * \brief Trie le vecteur donné en paramètre pour enlever tout les éléments en doubles.
     * \return le vecteur en paramètre sans les doublons.
     */
    static std::vector<g18::Move> sort(std::vector<g18::Move>);

};
}
#endif // GAME_H
