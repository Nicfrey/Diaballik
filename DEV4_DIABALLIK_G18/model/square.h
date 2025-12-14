#ifndef SQUARE_H
#define SQUARE_H
#include <optional>
#include "piece.h"

/*!
 * Espace de nommage du groupe 18
 */
namespace g18
{

/*!
 * \brief Permet de représenter une case sur un plateau de jeu style jeu d'échec. Il contient ou non une pièce.
 */
class Square
{

  public :

    /*!
     * \brief Constructeur de Square.
     */
    Square();

    /*!
     * \brief Getter de piece.
     * \return la valeur de piece.
     */
    std::optional<g18::Piece> & getPiece();

    /*!
     * \brief Place la pièce en paramètre sur la case.
     * \param piece_ une pièce.
     * \throws logic_error si la case est déjà occupée.
     */
    void put(g18::Piece piece_);

    /*!
     * \brief Indique si la case est libre ou non.
     * \return vrai si la case est libre, sinon faux.
     */
    bool isFree();

    /*!
     * \brief Indique si la pièce posée sur la case possède la couleur donnée en paramètre.
     * \param color_ une couleur.
     * \return vrai si la pièce posée sur la case possède la couleur donnée en paramètre, sinon faux.
     */
    bool hasColor(g18::PlayerColor color_);

    /*!
     * \brief Retire la pièce posée sur la case.
     * \throws logic_error s'il n'y a pas de pièce posée sur la case.
     */
    void remove();

    /*!
     * \brief Opérateur d'égalité entre deux cases.
     * \param rhs la seconde case.
     * \return vrai si les cases sont identiques, sinon faux.
     */
    bool operator==(const Square & rhs) const;

    /*!
     * \brief Opérateur d'inégalité entre deux cases.
     * \param rhs la seconde case.
     * \return vrai si les cases sont différentes, sinon faux.
     */
    bool operator!=(const Square & rhs) const;

  private :

    /*!
     * \brief piece pièce posée sur la case (optionnelle)
     */
    std::optional<g18::Piece>
    piece;

};
}

#endif
