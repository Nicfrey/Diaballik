#include "view/ui/endgui.h"
#include "ui_endgui.h"

endGUI::endGUI(std::optional<g18::Player> winner, QWidget * parent) :
    QDialog(parent),
    ui(new Ui::endGUI), winner_(winner), retryChoice(false)
{
    ui->setupUi(this);

    // Taille fixe de fenêtre + retirer le "?"
    this->setFixedSize(this->width(), this->height());
    this->setWindowFlag(Qt::WindowContextHelpButtonHint, false);

    setWinner();
}

endGUI::~endGUI()
{
    delete ui;
}

bool endGUI::start()
{
    this->exec();
    return retryChoice;
}

bool & endGUI::getRetryChoice()
{
    return retryChoice;
}

void endGUI::setWinner()
{
    if (winner_->getColor() == g18::PlayerColor::BLACK)
    {
        ui->congratulationsLabel->setText(ui->congratulationsLabel->text() +
                                          " noir !");
    }
    else
    {
        ui->congratulationsLabel->setText(ui->congratulationsLabel->text() +
                                          " blanc !");
    }
}

void endGUI::on_quitButton_clicked()
{
    retryChoice = false;
    close();
    destroy();
}

void endGUI::on_retryButton_clicked()
{
    retryChoice = true;
    close();
    destroy();
}
