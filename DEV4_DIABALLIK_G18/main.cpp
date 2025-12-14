#define CATCH_CONFIG_RUNNER

// Mettre RUN_TEST à 1 pour lancer les tests
// Mettre GRAPHIC à 0 pour lancer la version console du Diaballik
// Mettre GRAPHIC à 1 pour lancer la version graphique du Diaballik

#define RUN_TEST 0
#define GRAPHIC 1

#include "test/catch.hpp"
#include "controller/controller.h"
#include "view/view.h"
#include "model/keyboardAndStringConvert/keyboard.hpp"

/*!
 * \mainpage [DEV4] Diaballik du groupe 18
 *
 * Diaballik est un jeu de société combinatoire abstrait, créé par Philippe Lefrançois, composé d'un tablier de 7 par 7, c'est-à-dire de 49 cases.
 * Deux joueurs s'affrontent de manière similaire à deux équipes d'un sport collectif tel que le handball. Chaque équipe possède 7 pions dont un qui a le ballon de l'équipe.
 * Chaque équipe a donc son propre ballon. Le but du jeu est d'amener un pion dans le camp adverse avec le ballon.
 *
 */

#if RUN_TEST==1

int main(int argc, char * const argv[])
{
    Catch::Session().run(argc, argv);
}
#elif GRAPHIC == 1

#include <QApplication>
#include "view/ui/uiview.h"
int main(int argc, char * argv[])
{
    QApplication a(argc, argv);
    g18::UiView uiview;
    return a.exec();
}

#else

int readSize();
bool readVar();

int main()
{
    int size = readSize();
    bool var = readVar();

    // Jeu et vue initialisés
    g18::Game game;
    g18::View view;

    g18::Controller ctrl(&game, &view);
    ctrl.start(size, var);
}

/*!
 * \brief Demande à l'utilisateur d'entrer une taille de plateau.
 * \return une taille de plateau.
 */
int readSize()
{
    int size = 0;
    bool isSuccessful = false;
    std::cout << " [Configuration de la partie]" << std::endl;
    std::cout << "Veuillez choisir une taille de plateau (5, 7, 9) : ";

    while (!isSuccessful )
    {
        try
        {
            size = nvs::lineFromKbd<int>();
            while (size != 5 && size != 7 && size != 9)
            {
                std::cout <<
                          "* Mauvaise valeur, veuillez en rentrer une nouvelle (5, 7, 9) : ";
                size = nvs::lineFromKbd<int>();
            }
            isSuccessful  = true;
        }
        catch (const std::exception & e)
        {
            std::cout << "* Erreur : probleme de conversion (" << e.what() << ")"
                      << std::endl;
            std::cout << "* Veuillez rentrer une nouvelle valeur (5, 7, 9) : ";
        }
    }
    return size;
}

/*!
 * \brief Demande à l'utilisateur s'il souhaite jouer en mode variante.
 * \return vrai s'il indique vouloir jouer en mode variante, sinon faux.
 */
bool readVar()
{
    char var = 'n';
    bool isSuccessful = false;
    std::cout << "Souhaitez-vous jouer en mode variante ? (y/n) : ";

    while (!isSuccessful )
    {
        try
        {
            var = nvs::lineFromKbd<char>();
            while (var != 'y' && var != 'Y' && var != 'n' && var != 'N')
            {
                std::cout <<
                          "* Mauvaise valeur, veuillez en rentrer une nouvelle (y/n) : ";
                var = nvs::lineFromKbd<char>();
            }
            isSuccessful  = true;
        }
        catch (const std::exception & e)
        {
            std::cout << "* Erreur : probleme de conversion (" << e.what() << ")"
                      << std::endl;
            std::cout << "* Veuillez rentrer une nouvelle reponse (y/n) : ";
        }
    }

    switch (var)
    {
        case 'y' : return true;
        case 'Y' : return true;
        case 'n' : return false;
        case 'N' : return false;
    }
    return false;
}

#endif

