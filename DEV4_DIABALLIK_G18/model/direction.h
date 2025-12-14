#ifndef DIRECTION_H
#define DIRECTION_H

/*!
 * Espace de nommage du groupe 18
 */
namespace g18

{
/*!
 * \brief Permet de représenter 8 directions : haut, bas, gauche, droite ainsi que les diagonales.
    A chacune des directions est associée une valeur de mouvement horizontal et vertical.
 */
class Direction
{

  public :
    static const Direction UP;
    static const Direction DOWN;
    static const Direction LEFT;
    static const Direction RIGHT;
    static const Direction UP_LEFT;
    static const Direction UP_RIGHT;
    static const Direction DOWN_LEFT;
    static const Direction DOWN_RIGHT;

    /*!
     * \brief Constructeur privé de direction, permettant d'y associer des valeurs de mouvement.
     * \param _row déplacement horizontal de la direction.
     * \param _column déplacement vertical de la direction.
     */
    Direction(int _row, int _column);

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
     * \brief Opérateur d'égalité entre deux directions.
     * \param rhs la seconde direction.
     * \return vrai si les directions sont identiques, sinon faux.
     */
    bool operator==(const Direction & rhs) const;

    /*!
     * \brief Opérateur d'inégalité entre deux directions.
     * \param rhs la seconde direction.
     * \return vrai si les directions sont différentes, sinon faux.
     */
    bool operator!=(const Direction & rhs) const;

  private:
    int row; /*! Déplacement horizontal de la direction */
    int column; /*! Déplacement vertical de la direction */


};

inline const Direction Direction::UP = Direction(-1, 0);
inline const Direction Direction::DOWN = Direction(1, 0);
inline const Direction Direction::LEFT = Direction(0, -1);
inline const Direction Direction::RIGHT = Direction(0, 1);
inline const Direction Direction::UP_LEFT = Direction(-1, -1);
inline const Direction Direction::UP_RIGHT = Direction(-1, 1);
inline const Direction Direction::DOWN_LEFT = Direction(1, -1);
inline const Direction Direction::DOWN_RIGHT = Direction(1, 1);

}
#endif
