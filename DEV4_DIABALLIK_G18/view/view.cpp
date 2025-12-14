#include <iostream>
#include <sstream>
#include <algorithm>
#include "view/view.h"

g18::View::View()
{
    subject_ = new g18::Game();
    subject_->registerObserver(this);
}

g18::View::~View()
{
    subject_->unregisterObserver(this);
}

void g18::View::displayStart()
{
    displaySeparationDash(separationSize);
    std::cout << "[DEBUT DE PARTIE]" << std::endl << std::endl;
    g18::View::update(subject_);
    displayHelp();
}

void g18::View::update(const nvs::Subject * subject)
{
    if (subject != subject_) return;

    // Actions après update
    g18::View::displayPlayer(subject_->getCurrent());
    g18::View::displayRemainingMoves(subject_->getNbMove(),
                                     subject_->getNbPass());
    g18::View::displayBoard(subject_->getBoard());
}

void g18::View::displayQuit()
{
    std::cout << "Au revoir !" << std::endl;
    displaySeparationDash(separationSize);
}

void g18::View::displayError(const std::string & msg)
{
    std::cerr << "Erreur : " << msg << std::endl;
    displaySeparationDash(separationSize);
}

void g18::View::displaySelected(g18::Piece piece)
{
    std::cout << capitalize(pieceName(piece)) << " " <<  colorName(
                  piece.getColor())  <<
              " selectionne." << std::endl;
    displaySeparationDash(separationSize);
}

void g18::View::displayMoves(std::vector<g18::Move> moves)
{
    std::cout << moves.size() << " mouvement(s) possible(s). " <<
              std::endl;
    for (size_t i = 0; i < moves.size(); ++i)
    {
        if (moves[i].getPiece().getHasBall())
        {
            std::cout << "\t" << i << " - " << capitalize(pieceName(
                          moves[i].getPiece())) <<
                      " peut envoyer la balle vers la ligne " <<
                      moves[i].getEnd().getRow() + 1 << " et la colonne " <<
                      moves[i].getEnd().getColumn() + 1 << std::endl;
        }
        else
        {
            std::cout << "\t" << i << " - " << capitalize(pieceName(
                          moves[i].getPiece())) <<
                      " peut se deplacer sur la ligne " <<
                      moves[i].getEnd().getRow() + 1 << " et la colonne " <<
                      moves[i].getEnd().getColumn() + 1 << std::endl;
        }

    }
    displaySeparationDash(separationSize);
}

void g18::View::displayRemainingMoves(int nbMoves, int nbPass)
{
    std::cout << "[Mouvements restants] " << nbMoves << std::endl;
    std::cout << "[Passes restantes] " << nbPass << std::endl <<
              std::endl;
}


void g18::View::displayPlayer(g18::Player player)
{
    std::cout << "Tour du joueur : " << colorName(player.getColor()) <<
              std::endl <<
              std::endl;
}

void g18::View::displayHelp()
{
    std::cout << "Commandes :" << std::endl;
    std::cout << "* help : affiche la liste des commandes" << std::endl;
    std::cout << "* show : affiche le plateau de jeu" << std::endl;
    std::cout <<
              "* select [ligne] [colonne] : selectionne le support à la position donnee"
              << std::endl;
    std::cout <<
              "* moves : affiche la liste des mouvements possibles pour la piece selectionnee"
              << std::endl;
    std::cout << "* apply [index] : joue le mouvement a l'index concerne"
              <<
              std::endl;
    std::cout <<
              "* skip : passe son tour (seulement apres avoir effectue au moins un mouvement)"
              << std::endl;
    std::cout << "* quit : quitte le jeu" << std::endl;
    displaySeparationDash(separationSize);
}

std::vector<std::string> g18::View::askCommand()
{
    std::string ans;
    std::cout << "Entrez votre commande : ";
    try
    {
        // Je voulais utiliser la lecture du prof ici mais elle ne renvoie que le premier mot ?
        getline(std::cin, ans);
    }
    catch (const std::exception & e)
    {
        displayError(e.what());
    }
    displaySeparationDash(separationSize);

    // Conversion en minuscules
    std::transform(ans.begin(), ans.end(), ans.begin(), ::tolower);

    // Conversion en vector
    std::vector<std::string> ansArguments;
    std::istringstream iss(ans);
    for (std::string s; iss >> s;)
    {
        ansArguments.push_back(s);
    }
    return ansArguments;
}

void g18::View::displayBoard(Board board)
{
    displayBoardHeader(board);
    displayBoardBody(board);
    displaySeparationDash(separationSize);
}

void g18::View::displayCongratulations(std::optional<g18::Player>
                                       player)
{
    if (player)
    {
        std::cout << "Felicitations au joueur " << colorName(
                      player->getColor()) <<
                  " !" << std::endl;
    }
    else
    {
        std::cout << "Partie terminee : pas de gagnants" << std::endl;
    }

}

void g18::View::displayBoardHeader(g18::Board & board)
{
    std::cout << "  ";
    for (int i = 1; i <= board.getSize(); i++)
    {
        std::cout << "  " << i << " ";
    }
    std::cout << std::endl;

}

void g18::View::displayBoardOutline(g18::Board & board)
{
    std::cout << "  +";
    for (int i = 0; i < board.getSize(); i++)
    {
        std::cout << "---+";
    }
    std::cout << std::endl;
}

void g18::View::displayBoardBody(Board & board)
{
    displayBoardOutline(board);
    for (int i = 0; i < board.getSize(); ++i)
    {
        std::cout << i + 1 << " |";
        for (int j = 0; j < board.getSize(); j++)
        {
            g18::Position pos(i, j);
            if (board.isFree(pos))
            {
                std::cout << "   |";
            }
            else if (board.hasColor(pos, g18::PlayerColor::BLACK))
            {
                if (board.getPiece(pos)->getHasBall())
                {
                    std::cout << " N |" ;
                }
                else
                {
                    std::cout << " n |" ;
                }
            }
            else
            {
                if (board.getPiece(pos)->getHasBall())
                {
                    std::cout << " B |" ;
                }
                else
                {
                    std::cout << " b |" ;
                }
            }
        }
        std:: cout << std::endl;
        displayBoardOutline(board);
    }
}

void g18::View::displaySeparationDash(int nb)
{
    std::stringstream ss;
    for (int i = 0; i < nb; ++i)
    {
        ss << "-";
    }
    std::cout << ss.str() << std::endl;
}

std::string g18::View::pieceName(g18::Piece piece)
{
    if (piece.getHasBall())
    {
        return "support [AVEC] balle";
    }
    return "support [SANS] balle";

}

std::string g18::View::colorName(g18::PlayerColor color)
{
    if (color == PlayerColor::BLACK)
    {
        return "noir";
    }
    return "blanc";
}

std::string g18::View::capitalize(std::string string)
{
    if (!string.empty())
    {
        // Il n'est pas content parce que c'est un caractère plutôt qu'un entier mais c'est ok
        // toupper ne convertit pas s'il ne peut pas et le fera bien pour les caractères ASCII.
        string[0] = std::toupper(string[0]);
    }
    return string;
}

