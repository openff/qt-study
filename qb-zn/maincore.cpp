#include "maincore.h"
#include "ui_maincore.h"

MainCore::MainCore(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainCore)
{
    ui->setupUi(this);
    this->setWindowTitle("清北智能机器视觉软件");


}

MainCore::~MainCore()
{
    delete ui;
}
