#include "view/ui/introgui.h"
#include "ui_introgui.h"
#include <QPixmap>
#include <qdebug.h>

introGUI::introGUI(QDialog * parent) :
    QDialog(parent),
    ui(new Ui::introGUI), validationCheck(false)
{
    ui->setupUi(this);

    // Taille fixe de fenêtre + retirer le "?"
    this->setFixedSize(this->width(), this->height());
    this->setWindowFlag(Qt::WindowContextHelpButtonHint, false);

    // Place les éléments
    setLogo();
    setVarBox();
    setSizeBox();
}

introGUI::~introGUI()
{
    delete ui;
}

int introGUI::getSize()
{
    return size;
}

bool introGUI::getVar()
{
    return var;
}

void introGUI::setLogo()
{
    QPixmap logoSprite(":/ressources/logo");
    ui->logo->setPixmap(logoSprite);
    ui->logo->setScaledContents(true);
    ui->logo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
}

void introGUI::setVarBox()
{
    ui->varBox->addItem("Non");
    ui->varBox->addItem("Oui");
}

void introGUI::setSizeBox()
{
    ui->sizeBox->addItem("5");
    ui->sizeBox->addItem("7");
    ui->sizeBox->addItem("9");
}

void introGUI::on_validButton_clicked()
{
    size = ui->sizeBox->currentText().toInt();

    if (ui->varBox->currentText() == "Non")
    {
        var = false;
    }
    else
    {
        var = true;
    }

    validationCheck = true;
    close();
}

void introGUI::closeEvent(QCloseEvent * event)
{
    if (!validationCheck)
    {
        exit(1);
    }
}
