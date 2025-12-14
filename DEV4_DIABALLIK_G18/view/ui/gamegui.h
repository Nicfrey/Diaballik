#ifndef GAMEGUI_H
#define GAMEGUI_H

#include <QMainWindow>
#include "model/observer/observer.h"
#include "model/game.h"
#include <QMouseEvent>

/*!
 * Espace de nommage utilisé pour le GUI du Diaballik.
 */
namespace Ui
{
class gameGUI;
}

/*!
 * \brief Classe représentant la partie graphique de jeu de l'application.
 */
class gameGUI: public QMainWindow
{

    Q_OBJECT
  public:

    /*!
     * \brief Constructeur de la classe gameGUI.
     * \param parent le parent sur lequel est basée la classe.
     */
    explicit gameGUI(QWidget * parent = nullptr);

    /*!
     * \brief Destructeur de la classe gameGUI.
     */
    ~gameGUI() override;

    /*!
     * \brief Change le nom du joueur courant dans l'affichage.
     */
    void setCurrentPlayer(g18::Player);

    /*!
     * \brief Change le nombre de mouvements restants dans l'affichage.
     */
    void setNbMoves(int);

    /*!
     * \brief Change le nombre de passes restantes dans l'affichage.
     */
    void setNbPass(int);

    /*!
     * \brief Initialise le tableau de log.
     */
    void initializeLog();

    /*!
     * \brief Mets à jour le log avec le mouvement donné en paramètre.
     * \param move un mouvement.
     */
    void updateLog(g18::Move move);

    /*!
     * \brief Mets à jour l'affichage du plateau en fonction de la situation de jeu.
     */
    void updateBoard();

    /*!
     * \brief Remplace l'attribut game avec celui mis en paramètre.
     */
    void setGame(g18::Game *);


  private:

    /*! \brief Le sujet observé. */
    g18::Game * game_;

    /*!
     * \brief Attribut référaçant les visuels graphiques (labels, formulaires, etc.).
     */
    Ui::gameGUI * ui;

    /*!
     * \brief Renvoie le nom de fichier contenant l'image de la pièce.
     * \param piece une pièce.
     */
    QString getPieceFile(std::optional<g18::Piece> piece);

    /*!
     * \brief Gère le programme lorsque l'on clique dessus.
     * \param event l'évènement de clic.
     */
    void mousePressEvent(QMouseEvent * event) override;

    /*!
     * \brief Affiche sur le plateau les mouvements possibles de la pièce sélectionnée.
     */
    void showPossibleMoves();

    /*!
     * \brief Fonction qui recherche les bonnes images pour une case précise.
     * \param row l'axe des x dans le tableau de jeu.
     * \param column l'axe des y dans le tableau de jeu.
     * \return le chemin de l'image de fond dans les ressources du projet.
     */
    QString searchImageBackground(int, int);

    /*!
     * \brief Dé(grise)le bouton si ce dernier devient (in)utilisable.
     */
    void updateSkipButton();

    /*!
     * \brief Mets à jour le log avec une action "skip".
     */
    void updateLogSkip();

  private slots:

    /*!
     * \brief Gère l'action quand le bouton "Passer son tour" est cliqué.
     */
    void on_skipButton_clicked();

};

#endif // GAMEGUI_H
