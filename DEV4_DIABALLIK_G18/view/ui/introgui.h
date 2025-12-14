#ifndef INTROGUI_H
#define INTROGUI_H

#include <QDialog>

/*!
 * Espace de nommage utilisé pour le GUI du Diaballik.
 */
namespace Ui
{
class introGUI;
}

/*!
 * \brief Classe représentant la partie graphique d'introduction de l'application.
 */
class introGUI : public QDialog
{
    Q_OBJECT
  public:

    /*!
     * \brief Constructeur de la classe introGUI.
     * \param parent le parent sur lequel est basée la classe.
     */
    explicit introGUI(QDialog * parent = nullptr);

    /*!
     * \brief Destructeur de la classe introGUI.
     */
    ~introGUI() override;

    /*!
     * \brief Getter de size.
     * \return la valeur de size.
     */
    int getSize();

    /*!
     * \brief Getter de var.
     * \return la valeur de var.
     */
    bool getVar();

  private:

    /*!
     * \brief Attribut référaçant les visuels graphiques (labels, formulaires, etc.).
     */
    Ui::introGUI * ui;

    /*!
     * \brief Vérifie si une validation a bien été effectuée.
     */
    bool validationCheck;

    /*!
     * \brief Stocke l'information de taille donnée.
     */
    int size;

    /*!
     * \brief Stocke l'information de mode de jeu donné.
     */
    bool var;

    /*!
     * \brief Place l'image associée au logo.
     */
    void setLogo();

    /*!
     * \brief Initialise la boîte permettant de choisir le mode de jeu.
     */
    void setVarBox();

    /*!
     * \brief Initialise la boîte permettant de choisir la taille de plateau.
     */
    void setSizeBox();

    /*!
     * \brief Gère le comportement du programme lorsque la fenêtre est fermée.
     * \param event l'évènement de fermeture.
     */
    void closeEvent(QCloseEvent * event) override;

  private slots:

    /*!
     * \brief Valide le résultat et stocke les nouvelles données.
     */
    void on_validButton_clicked();
};

#endif // INTROGUI_H
