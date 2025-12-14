#ifndef BOARD_H
#define BOARD_H
#include "square.h"
#include "position.h"
#include "player.h"
#include <vector>
#include <list>

/*!
 * Espace de nommage du groupe 18
 */
namespace g18
{

/*!
 * \brief Permet de représenter le plateau de jeu.
 * Il possède une taille définie par l'utilisateur.
 */
class Board
{
  public:

    /*!
     * \brief Constructeur de Board.
     * \param size_ la taille du plateau de jeu.
     * \throws logic_error si la taille de plateau donnée est incorrecte.
     */
    explicit Board(int size_ = 5);

    /*!
     * \brief Getter de size.
     * \return la valeur de size.
     */
    int getSize() const;

    /*!
     * \brief Regénère le plateau avec la taille donnée en paramètre.
     */
    void setSize(int);

    /*!
     * \brief Vérifie si la position en paramètre se trouve sur le plateau de jeu.
     * \param position une position.
     * \return vrai si la position se trouve sur le plateau, sinon faux.
     */
    bool isInside(g18::Position position) const;

    /*!
     * \brief Retourne la case se trouvant à la position donnée.
     * \param position une position.
     * \throws logic_error si la position ne se trouve pas sur le plateau de jeu.
     * \return la case à la position donnée.
     */
    g18::Square & getSquare(g18::Position position);

    /*!
     * \brief Place une pièce sur la case se trouvant à la position donnée.
     * \param piece une pièce.
     * \param position une position.
     * \throws logic_error si la position ne se trouve pas sur le plateau ou si la case est déjà occupée.
     */
    void put(g18::Piece piece, g18::Position position);

    /*!
     * \brief Retire une pièce d'une case sur le plateau de jeu
     * \param position à laquelle on veut retirer une pièce
     * \throws logic_error si la position ne se trouve pas sur le plateau et si il n'y a pas de pièce sur la case.
     */
    void remove(g18::Position position);

    /*!
     * \brief Vérifie si la case à la position donnée est libre ou non.
     * \param position une position.
     * \throws logic_error si la position ne se trouve pas sur plateau de jeu.
     * \return vrai si la case est libre, sinon faux.
     */
    bool isFree(g18::Position position);

    /*!
     * \brief Vérifie si la pièce à la position donnée possède la couleur en paramètre.
     * \param position une position.
     * \param color une couleur.
     * \throws logic_error si la position ne se trouve pas sur le plateau de jeu ou si il n'y a pas de pièce sur la case.
     * \return vrai si la pièce à la position donnée possède la couleur en paramètre, sinon faux.
     */
    bool hasColor(g18::Position position, g18::PlayerColor color);

    /*!
     * \brief Renvoie la pièce qui se trouve à la position donnée sur le plateau de jeu.
     * \param position une position.
     * \throws logic_error si la position ne se trouve pas sur le plateau de jeu.
     * \return la pièce qui se trouve à la position donnée sur le plateau de jeu (vide ou non).
     */
    std::optional<g18::Piece> & getPiece(g18::Position position);

    /*!
     * \brief Retourne toutes les positions où se trouvent les pièces du joueur donné en paramètre.
     * \param player un joueur.
     * \return la liste des positions où se trouvent les pièces du joueur donné en paramètre.
     */
    std::vector<g18::Position> getTakenSquare(g18::Player player);

    /*!
     * \brief isMyOwn
     * \param position
     * \return
     */
    bool isMyOwn(g18::Position position, g18::PlayerColor color);

    /*!
     * \brief Opérateur d'égalité entre deux plateaux.
     * \param rhs le second plateau.
     * \return vrai si les plateaux sont identiques, sinon faux.
     */
    bool operator==(const Board & rhs) const;

    /*!
     * \brief Opérateur d'inégalité entre deux plateaux.
     * \param rhs le second plateau.
     * \return vrai si les plateaux sont différents, sinon faux.
     */
    bool operator!=(const Board & rhs) const;

  private:

    /*!
     * \brief squares le plateau de jeu est représenté sous forme d'un vector de vectors.
     */
    std::vector<std::vector<g18::Square>>
                                       squares;
    /*!
     * \brief size la taille du plateau de jeu
     */
    int size;
};
}
#endif // BOARD_H
