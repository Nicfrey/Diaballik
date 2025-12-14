#ifndef POSITION_H
#define POSITION_H

#include <string>
#include <ostream>
#include "direction.h"

/*!
 * Espace de nommage du groupe 18
 */
namespace g18
{

/*!
 * \brief Permet de représenter une position sur le plateau de jeu, à partir de coordonnées x et y.
 */
class Position
{

  public :

    /*!
     * \brief Constructeur de position.
     * \param row_ ligne de la position.
     * \param column_ colonne de la position.
     */
    Position(int row_, int column_);

    /*!
     * \brief Getter de row.
     * \return la valeur de row.
     */
    int getRow() const;

    /*!
     * \brief Getter de column.
     * \return la valeur de column.
     */
    int getColumn() const;

    /*!
     * \brief Renvoie la position voisine à la position courante dans la direction donnée.
     * \param direction une direction.
     * \return la position voisine à la position courante dans la direction donnée.
     */
    Position next(g18::Direction direction);

    /*!
     * \brief Opérateur d'égalité entre deux positions.
     * \param rhs la seconde position.
     * \return vrai si les positions sont identiques, sinon faux.
     */
    bool operator==(const Position & rhs) const;

    /*!
     * \brief Opérateur d'inégalité entre deux positions.
     * \param rhs la seconde position.
     * \return vrai si les positions sont différentes, sinon faux.
     */
    bool operator!=(const Position & rhs) const;

  private :

    /*!
     * \brief row ligne de la position.
     */
    int row;

    /*!
     * \brief column colonne de la position.
     */
    int column;

};
}
#endif
