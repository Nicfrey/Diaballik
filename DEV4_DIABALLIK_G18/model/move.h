#ifndef MOVE_H
#define MOVE_H
#include "piece.h"
#include "position.h"

/*!
 * Espace de nommage du groupe 18
 */
namespace g18
{

/*!
 * \brief Représente un mouvement de pièce ou de balle au sein du jeu.
 * Il est défini par la pièce en question, la position de départ et la position de fin.
 */
class Move
{

  public :
    /*!
     * \brief Constructeur de Move.
     * \param piece_ la pièce concernée par le mouvement.
     * \param start_ la position de départ.
     * \param end_ la position d'arrivée
     */
    Move(g18::Piece piece_, g18::Position start_, g18::Position end_);

    /*!
     * \brief Getter de piece.
     * \return la valeur de piece.
     */
    g18::Piece getPiece() const;

    /*!
     * \brief Getter de start.
     * \return la valeur de start.
     */
    g18::Position getStart() const;

    /*!
     * \brief Getter de end.
     * \return la valeur de end.
     */
    g18::Position getEnd() const;

    /*!
     * \brief Opérateur d'égalité entre deux mouvements.
     * \param rhs le second mouvement.
     * \return vrai si les mouvements sont identiques, sinon faux.
     */
    bool operator==(const Move & rhs) const;

    /*!
     * \brief Opérateur d'inégalité entre deux mouvements.
     * \param rhs le second mouvement.
     * \return vrai si les mouvements sont différents, sinon faux.
     */
    bool operator!=(const Move & rhs) const;

  private :

    /*!
     * \brief piece pièce concernée par le mouvement.
     */
    g18::Piece piece;

    /*!
     * \brief start position de départ.
     */
    g18::Position start;

    /*!
     * \brief end position d'arrivée.
     */
    g18::Position end;

};
}

#endif
