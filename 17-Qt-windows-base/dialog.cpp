#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    Dialog::setWindowsBase();
}
void Dialog::setWindowsBase(){
    QGridLayout * grid = new QGridLayout(this);
    QLabel* withk = new QLabel("with(): ");
    widthv = new QLabel;
    QLabel* heightk = new QLabel("height(): ");
    heightv = new QLabel;
    QLabel* sizek = new QLabel("size(): ");
    sizev = new QLabel;
    QLabel* Geometryk = new QLabel("Geometry(): ");
    Geometryv = new QLabel;
    QLabel* rectk = new QLabel("rect(): ");
    rectv = new QLabel;

    grid->addWidget(withk,0,0);
    grid->addWidget(widthv,0,1);
    grid->addWidget(heightk,1,0);
    grid->addWidget(heightv,1,1);
    grid->addWidget(sizek,2,0);
    grid->addWidget(sizev,2,1);
    grid->addWidget(Geometryk,3,0);
    grid->addWidget(Geometryv,3,1);
    grid->addWidget(rectk,4,0);
    grid->addWidget(rectv,4,1);

    updateWindowInfo();

}
void Dialog::resizeEvent(QResizeEvent *event)  {
    updateWindowInfo();
}

void Dialog::moveEvent(QMoveEvent* event)  {
    updateWindowInfo();
}
void Dialog::updateWindowInfo(){
    widthv->setText(QString::number(this->width()));
    heightv->setText(QString::number(this->height()));
    sizev->setText(QString::number(this->size().width()) + ", " + QString::number(this->size().height()));
    Geometryv->setText(QString::number(this->geometry().x()) + ", " + QString::number(this->geometry().y())
                       + ", " + QString::number(this->geometry().width()) + ", " +
                       QString::number(this->geometry().height()));
    rectv->setText(QString::number(this->rect().x()) + ", " + QString::number(this->rect().y()) + ", "
                   + QString::number(this->rect().width()) + ", " + QString::number(this->rect().height()));

}
Dialog::~Dialog()
{
    delete ui;
}

