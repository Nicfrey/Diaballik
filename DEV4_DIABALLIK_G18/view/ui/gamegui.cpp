#include "view/ui/gamegui.h"
#include "view/ui/endgui.h"
#include "ui_gamegui.h"
#include "view/ui/introgui.h"
#include <QDebug>
#include <iostream>
#include <sstream>

gameGUI::gameGUI(QWidget * parent) :
    QMainWindow(parent), game_{},
    ui(new Ui::gameGUI)
{
    ui->setupUi(this);
}

gameGUI::~gameGUI()
{
    delete ui;
}

void gameGUI::setGame(g18::Game * game)
{
    game_ = game;
}

void gameGUI::setCurrentPlayer(g18::Player player)
{
    if (player.getColor() == g18::PlayerColor::BLACK)
    {
        ui->currentPlayer->setText("Noir");
    }
    else
    {
        ui->currentPlayer->setText("Blanc");
    }
}

void gameGUI::setNbMoves(int nbMove)
{
    std::string s = std::to_string(nbMove);
    ui->nbMove->setText(QString::fromStdString(s));
}

void gameGUI::setNbPass(int nbPass)
{
    std::string s = std::to_string(nbPass);
    ui->nbPass->setText(QString::fromStdString(s));
}


QString gameGUI::searchImageBackground(int i, int j)
{
    QString answer;
    if ((i % 2 == 0 && j % 2 == 0) || (i % 2 != 0 && j % 2 != 0))
    {
        return QString::fromStdString(":/ressources/backBlack");
    }
    else
    {
        return QString::fromStdString(":/ressources/backWhite");
    }

}

void gameGUI::updateBoard()
{
    // Reset du plateau (à défaut d'avoir trouvé comment gérer le stack des éléments).
    if (ui->gameBoard->count() > 0)
    {
        ui->gameBoard->removeItem(ui->gameBoard->itemAt(0));
    }

    // On reset le bouton skip
    updateSkipButton();

    // On remplit avec les pièces
    int boardSize = game_->getBoard().getSize();
    for (int i{0}; i < boardSize; i++)
    {
        for (int j{0}; j < boardSize; j++)
        {
            g18::Position currentPos{i, j};
            QLabel * background = new QLabel;
            background->setPixmap(searchImageBackground(i, j));
            background->setScaledContents(true);
            background->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
            ui->gameBoard->addWidget(background, i, j);
            if (!game_->getBoard().isFree(currentPos))
            {
                QLabel * piece = new QLabel;
                piece->setScaledContents(true);
                piece->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

                std::optional<g18::Piece> gamePiece = game_->getBoard().getPiece(
                        currentPos);

                piece->setPixmap(getPieceFile(gamePiece));
                ui->gameBoard->addWidget(piece, i, j);
            }
        }
    }
}

void gameGUI::mousePressEvent(QMouseEvent * event)
{
    QWidget * widget {childAt(event->pos())};
    int index = ui->gameBoard->indexOf(widget);
    int x, y, xspan, yspan {0};
    bool successfulMove = false;

    // 1) Le clic droit permet de désélectionner une pièce.
    if (event->button() == Qt::RightButton)
    {
        game_->unselect();
        updateBoard();
    }
    else
    {
        // 2) On a utilisé le clic gauche sur une case du plateau.
        if (index != -1)
        {
            ui->gameBoard->getItemPosition(index, &x, &y, &xspan, &yspan);

            // Le sujet est sélectionné et on clique sur un possible mouvement
            if (game_->getSelectedPosition().has_value())
            {
                for (g18::Move move : game_->getMoves())
                {
                    if (move.getEnd().getRow() == x && move.getEnd().getColumn() == y)
                    {
                        try
                        {
                            updateLog(move);
                            game_->move(move);
                            successfulMove = true;
                        }
                        catch (const std::exception & e)
                        {
                            qDebug() << "Erreur : " << e.what();
                        }
                    }
                }
            }

            // Le mouvement n'a pas réussi (pas de sujet sélectionné et/ou mouvement impossible)
            if (!successfulMove)
            {
                try
                {
                    game_->select(g18::Position(x, y));
                    updateBoard();
                    showPossibleMoves();
                }
                catch (const std::exception & e)
                {
                    qDebug() << "Erreur : " << e.what();
                }
            }
        }
    }
}

QString gameGUI::getPieceFile(std::optional<g18::Piece> piece)
{
    if (piece->getHasBall())
    {
        if (piece->getColor() == g18::PlayerColor::BLACK)
        {
            return ":/ressources/blackBall";
        }
        else
        {
            return ":/ressources/whiteBall";
        }
    }
    else
    {
        if (piece->getColor() == g18::PlayerColor::BLACK)
        {
            return ":/ressources/black";
        }
        else
        {
            return ":/ressources/white";
        }
    }
}

void gameGUI::showPossibleMoves()
{
    try
    {
        // Renvoie une exception si impossible de le récupérer.
        g18::Piece selected = game_->getSelected();

        // Aura de sélection
        for (g18::Move move : game_->getMoves())
        {
            QLabel * selectedOutline = new QLabel;
            selectedOutline->setScaledContents(true);
            selectedOutline->setSizePolicy(QSizePolicy::Ignored,
                                           QSizePolicy::Ignored);
            selectedOutline->setPixmap(
                QString::fromStdString(":/ressources/selected"));
            g18::Position pos = move.getEnd();
            ui->gameBoard->addWidget(selectedOutline, pos.getRow(),
                                     pos.getColumn());
        }
    }
    catch (const std::exception & e)
    {
        qDebug() << "Erreur : " << e.what();
    }
}

void gameGUI::initializeLog()
{
    // Configurations du squelette
    ui->logTable->clearContents();
    ui->logTable->setRowCount(0);
    ui->logTable->setColumnCount(4);

    QStringList tableHeader;
    tableHeader << "ID" << "Joueur" << "Action" << "Position";

    ui->logTable->setHorizontalHeaderLabels(tableHeader);
    ui->logTable->verticalHeader()->setVisible(false);
    ui->logTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);
    ui->logTable->setSortingEnabled(false);

    // Non cliquable
    ui->logTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->logTable->setFocusPolicy(Qt::NoFocus);
    ui->logTable->setSelectionMode(QAbstractItemView::NoSelection);

}

void gameGUI::updateLog(g18::Move move)
{
    int row = ui->logTable->rowCount();
    std::string player;
    std::string action;
    std::stringstream position;

    // Joueur
    if (move.getPiece().getColor() == g18::PlayerColor::BLACK)
    {
        player = "Noir";

    }
    else
    {
        player = "Blanc";
    }

    // Action
    if (move.getPiece().getHasBall())
    {
        action = "Passe la balle";
    }
    else
    {
        action = "Déplacement";
    }

    // Position
    position << "(" << move.getEnd().getRow() << ";" <<
             move.getEnd().getColumn() << ")";

    ui->logTable->insertRow(row);
    ui->logTable->setItem(row, 0,
                          new QTableWidgetItem(QString::fromStdString(std::to_string(row))));
    ui->logTable->setItem(row, 1,
                          new QTableWidgetItem(QString::fromStdString(player)));
    ui->logTable->setItem(row, 2,
                          new QTableWidgetItem(QString::fromStdString(action)));
    ui->logTable->setItem(row, 3,
                          new QTableWidgetItem(QString::fromStdString(position.str())));
}

void gameGUI::updateSkipButton()
{
    if (game_->getNbMove() != 2 || game_->getNbPass() != 1)
    {
        ui->skipButton->setEnabled(true);
    }
    else
    {
        ui->skipButton->setEnabled(false);
    }
}

void gameGUI::on_skipButton_clicked()
{
    try
    {
        game_->skipTurn();
        updateLogSkip();

    }
    catch (const std::exception & e)
    {
        qDebug() << "Erreur : " << e.what();
    }
}

void gameGUI::updateLogSkip()
{
    int row = ui->logTable->rowCount();
    std::string player;
    std::string action = "Passe son tour";
    std::string position = "X";

    // Le joueur ayant passé son tour est l'adversaire à ce moment.
    if (game_->getCurrent().getColor()==g18::PlayerColor::BLACK)
    {
        player = "Blanc";

    }
    else
    {
        player = "Noir";
    }

    ui->logTable->insertRow(row);
    ui->logTable->setItem(row, 0,
                          new QTableWidgetItem(QString::fromStdString(std::to_string(row))));
    ui->logTable->setItem(row, 1,
                          new QTableWidgetItem(QString::fromStdString(player)));
    ui->logTable->setItem(row, 2,
                          new QTableWidgetItem(QString::fromStdString(action)));
    ui->logTable->setItem(row, 3,
                          new QTableWidgetItem(QString::fromStdString(position)));
}

