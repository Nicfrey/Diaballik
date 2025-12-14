#ifndef PIECE_H
#define PIECE_H
#include "playercolor.h"

/*!
 * Espace de nommage du groupe 18
 */
namespace g18

{
/*!
 * \brief Les pièces représentent des supports de jeu. Une pièce peut avoir une bille ou non.
    Une couleur permet de définir à quel joueur le support appartient.
 */
class Piece
{

  public:

    /*!
     * \brief Constructeur de Piece.
     * \param color_ la couleur de la pièce.
     * \param hasBall_ vrai si le support possède la balle, sinon faux.
     */
    Piece(g18::PlayerColor color_, bool hasBall_ = false);

    /*!
     * \brief Getter de hasBall.
     * \return la valeur de hasBall.
     */
    bool getHasBall() const;

    /*!
     * \brief Getter de color.
     * \return la valeur de color.
     */
    g18::PlayerColor getColor() const;

    /*!
     * \brief Pose une balle sur le support.
     * \throws logic_error s'il y a déjà une balle sur le support.
     */
    void putBall();

    /*!
     * \brief Retire la balle du support.
     * \throws logic_error s'il n'y a pas de balle sur le support.
     */
    void removeBall();

    /*!
     * \brief Opérateur d'égalité entre deux pièces.
     * \param rhs la seconde pièce.
     * \return vrai si les pièces sont identiques, sinon faux.
     */
    bool operator==(Piece const & rhs) const;

    /*!
     * \brief Opérateur d'inégalité entre deux pièces.
     * \param rhs la seconde pièce.
     * \return vrai si les pièces sont différentes, sinon faux.
     */
    bool operator!=(const Piece & rhs) const;

  private:

    /*!
     * \brief color couleur de la pièce.
     */
    g18::PlayerColor color;

    /*!
     * \brief hasBall indique si le support possède la balle ou non.
     */
    bool hasBall;

};
}
#endif
