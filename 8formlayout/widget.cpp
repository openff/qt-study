#include "widget.h"
#include <QFormLayout>
#include<QLabel>
#include<QLineEdit>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("表单测试");
    setFixedSize(350,300);

    QFormLayout* qformly=new QFormLayout(this);
    QLineEdit *le = new QLineEdit();
    QLineEdit *le2 = new QLineEdit();
    QLineEdit *le3 = new QLineEdit();

    qformly->addRow("学号",le);
    qformly->addRow("姓名",le2);
    qformly->addRow("分数",le3);

    qformly->setSpacing(10);
    //文本与输入框 水平对齐
    qformly->setRowWrapPolicy(QFormLayout::WrapLongRows);
    //垂直对齐
    qformly->setRowWrapPolicy(QFormLayout::WrapAllRows);
    qformly->setAlignment(Qt::AlignCenter);
}

Widget::~Widget()
{
}

