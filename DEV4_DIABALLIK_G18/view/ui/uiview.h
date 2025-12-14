#ifndef UIVIEW_H
#define UIVIEW_H
#include "view/view.h"
#include "view/ui/gamegui.h"
#include "view/ui/endgui.h"
#include "view/ui/introgui.h"
#include "controller/controllerui.h"
namespace g18
{

class UiView : public g18::View
{
  public:

    /*!
     * \brief Constructeur de la classe UiView
     */
    UiView();

    /*!
     * Destructeur de la classe UiView
     */
    ~UiView() override;

    /*!
     * \brief fonction qui va s'occuper du début de la partie
     */
    void start();

    /*!
     * \brief Mise à jour de l'observateur.
     *
     * Si subject est bien l'adresse de la partie observée, l'observateur
     * mets à jour l'affichage en sortie standard. Sinon, il ne se passe rien.
     * \param subject le g18::Game qui notifie un changement d'état.
     */
    void update(const nvs::Subject * subject) override;

    /*!
     * \brief Affiche le plateau de jeu.
     */
    void displayGameBoard();

    /*!
     * \brief Affiche le joueur.
     * \param player un joueur.
     */
    void displayPlayer(g18::Player player) override;

    /*!
     * \brief Affiche le nombre de mouvements et passes restants.
     * \param nbMoves le nombre de mouvements restants.
     * \param nbPass le nombre de passes restantes.
     */
    void displayRemainingMoves(int nbMoves, int nbPass) override;

    /*!
     * \brief Affiche un message de félicitations au joueur donné.
     * \param player un joueur.
     */
    void displayCongratulations(std::optional<g18::Player> player)
    override;

  private:

    /*!
     * \brief Contrôleur de la partie grapgique du jeu.
     */
    g18::ControllerUi * _ctrl;

    /*!
     * \brief Attribut représentant l'instance de jeu.
     */
    g18::Game * _game;

    /*!
     * \brief Attribut représentant la partie visuelle principale du jeu.
     */
    gameGUI * _gamegui;

    /*!
     * \brief Attribut représentant le dialogue de début de partie.
     */
    introGUI * _beginDialog;

    /*!
     * \brief Attribut représentant le dialogue de fin de partie.
     */
    endGUI * _endgui;

    /*!
     * \brief Affiche la boite de dialogue de début de programme..
     */
    void displayBegin();

    /*!
     * \brief Affiche le jeu en tant que tel.
     */
    void displayGame();

    /*!
     * \brief Fonction qui iniitalise le plateau de jeu pour la première fois lorsque la boite de dialogue se termine.
     */
    void initializeBoard();
};
}
#endif // UIVIEW_H
