#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    Widget::setDefualt();
}
void Widget::setDefualt(){
    QString qss="color:#BECEC6;background:qlineargradient(spread:pad,x1:0,y1:0,x2:0,y2:1,stop:0 #1B3152,stop:1 #255C80);";
    this->setStyleSheet(qss);


    ui->widget_1->setText("主页");
    ui->widget_1->setImg(":/new/prefix1/C:/Users/jbj/Pictures/test/v-home.png");

    ui->widget_2->setText("通讯录");
    ui->widget_2->setImg(":/new/prefix1/C:/Users/jbj/Pictures/test/v-contact.png");

    ui->widget_3->setText("相册");
    ui->widget_3->setImg(":/new/prefix1/C:/Users/jbj/Pictures/test/v-img.png");

    ui->widget_4->setText("录音");
    ui->widget_4->setImg(":/new/prefix1/C:/Users/jbj/Pictures/test/v-record.png");
    update();


}
Widget::~Widget()
{
    delete ui;
}

