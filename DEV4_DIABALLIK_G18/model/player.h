#ifndef PLAYER_H
#define PLAYER_H
#include "playercolor.h"

/*!
 * Espace de nommage du groupe 18
 */
namespace g18
{

/*!
 * \brief Cette classe représente un joueur défini par une couleur.
 */
class Player
{

  public:

    /*!
     * \brief Constructeur de Player.
     * \param color_ la couleur du joueur.
     */
    explicit Player(g18::PlayerColor color_);

    /*!
     * \brief Getter de color.
     * \return la valeur de color.
     */
    g18::PlayerColor getColor() const;

    /*!
     * \brief Opérateur d'égalité entre deux joueurs.
     * \param rhs le second joueur.
     * \return vrai si les joueurs sont identiques, sinon faux.
     */
    bool operator==(const Player & rhs) const;

    /*!
     * \brief Opérateur d'inégalité entre deux joueurs.
     * \param rhs le second joueur.
     * \return vrai si les joueurs sont différents, sinon faux.
     */
    bool operator!=(const Player & rhs) const;

  private:

    /*!
     * \brief color couleur du joueur.
     */
    g18::PlayerColor color;

};
}

#endif
