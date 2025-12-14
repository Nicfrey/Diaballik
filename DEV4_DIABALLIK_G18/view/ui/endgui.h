#ifndef ENDGUI_H
#define ENDGUI_H

#include <QDialog>
#include "model/player.h"

/*!
 * Espace de nommage utilisé pour le GUI du Diaballik.
 */
namespace Ui
{
class endGUI;
}

/*!
 * \brief Classe représentant la partie graphique de fin d'application.
 */
class endGUI : public QDialog
{
    Q_OBJECT

  public:

    /*!
     * \brief Constructeur de la classe endGUI.
     * \param winner le gagnant de la partie.
     * \param parent le parent sur lequel est basée la classe.
     */
    explicit endGUI(std::optional<g18::Player> winner,
                    QWidget * parent = nullptr);

    /*!
     * \brief Destructeur de la classe endGUI.
     */
    ~endGUI();

    /*!
     * \brief Démarre l'écran de fin.
     * \return vrai si l'on veut recommencer la partie, faux sinon.
     */
    bool start();

    bool & getRetryChoice();


  private:

    /*!
     * \brief Attribut référaçant les visuels graphiques (labels, formulaires, etc.).
     */
    Ui::endGUI * ui;

    /*!
     * \brief Gagnant de la partie.
     */
    std::optional<g18::Player> winner_;

    /*!
     * \brief Choix de fin de partie.
     */
    bool retryChoice;

    /*!
     * \brief Place le nom du gagnant au sein de la fenêtre.
     */
    void setWinner();

  private slots:

    /*!
     * \brief Gère l'action quand le bouton "Quitter" est cliqué.
     */
    void on_quitButton_clicked();

    /*!
     * \brief Gère l'action quand le bouton "Recommencer" est cliqué.
     */
    void on_retryButton_clicked();
};

#endif // ENDGUI_H
