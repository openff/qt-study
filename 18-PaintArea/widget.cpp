#include "widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    Widget::setPaintArea();


}
void Widget::setPaintArea()
{
    QLabel* lb = new QLabel("形状: ");
    QComboBox* cb = new QComboBox;
    cb->addItem("直线",paintarea::shape::LINE);
    cb->addItem("矩形",paintarea::shape::RECT);

    QGridLayout* grid= new QGridLayout;
    grid->addWidget(lb,0,0);
    grid->addWidget(cb,0,1);

    QHBoxLayout* h = new QHBoxLayout(this);
    paint = new paintarea(this);
    h->addWidget(paint);
    h->addLayout(grid);



    //显示默认的图形
    connect(cb,QOverload<int>::of(&QComboBox::activated),this,[this,cb](int v){

        paintarea::shape sp=paintarea::shape(cb->itemData(v,Qt::UserRole).toInt());
        this->paint->setShape(sp);

    });
    cb->setCurrentIndex(0);
}

Widget::~Widget()
{
}

