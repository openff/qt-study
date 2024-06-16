#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    qpbt1  = new QPushButton(this);
    qpbt1->setText("菜单");
    //固定高度
    qpbt1->setFixedHeight(120);
    //边距
    qpbt1->setContentsMargins(2,2,2,2);
    //尺寸策略
    qpbt1->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

    qpbt3 = new QPushButton("订单",this);
    qpbt3->setFixedHeight(120);
    qpbt3->setContentsMargins(2,2,2,2);
    qpbt3->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

    qpbt2 = new QPushButton("付款",this);
    qpbt2->setFixedHeight(20);
    qpbt2->setContentsMargins(2,2,2,2);
    //
    qpbt2->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

    gridly = new QGridLayout;
    gridly->addWidget(qpbt1,0,0,2,2);
    gridly->addWidget(qpbt2,0,3);
    gridly->addWidget(qpbt3,0,4);
    //设置布局中各个 Widget 之间的间距。
    gridly->setSpacing(10);
    gridly->setMargin(20);

    setLayout(gridly);
}

Widget::~Widget()
{
    delete ui;
}

