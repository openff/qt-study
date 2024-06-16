#include "dialog.h"
#include "ui_dialog.h"
static const double PI=3.1415;
Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    lab1 = new QLabel(this);
    lab1->setText(tr("请输入圆形半径："));
    lab2 = new QLabel(this);

    qpb = new QPushButton(this);
    qpb->setText(tr("计算体积"));

    qle = new QLineEdit(this);

    QGridLayout * qgl = new QGridLayout(this);
    qgl->addWidget(lab1,0,0);
    qgl->addWidget(qle,0,1);
    qgl->addWidget(lab2,1,0);
    qgl->addWidget(qpb,1,1);

    connect(qle,SIGNAL(textChanged(QString)),this,SLOT(calcBallVolume()));
}
void Dialog::calcBallVolume(){
    QString pull,push;
    bool isData;
    push = qle->text();

    int values = push.toUInt(&isData);
    double data = 4.0/3.0*PI*values*values*values;
    lab2->setText(pull.setNum(data));
}
Dialog::~Dialog()
{
    delete ui;
}

