#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

#include<QGroupBox>    //容器控件,用于将相关的控件组合在一起,并提供一个可选的标题。
#include<QPushButton>  //常见的按钮控件
#include<QRadioButton>  //单选按钮控件
//布局管理器  垂直排列  网格布局
#include<QVBoxLayout>
#include<QGridLayout>
#include<QCheckBox>
#include<QMenu>
#include<QHBoxLayout>
//滚动区域
#include<QScrollArea>
#include<QLabel>

//标题盒
#include<QTabWidget>
#include<QLineEdit>
#include <QMessageBox>

//边框  https://blog.csdn.net/qq_37529913/article/details/132705090
#include<QFrame>

//停靠窗口 https://blog.csdn.net/qq_39295354/article/details/104036697
#include<QDockWidget>

class Widget : public QWidget
{
    Q_OBJECT
private:
    QGroupBox * gbox;
    QPushButton* pbutton;
    QRadioButton* rbutton;
    QVBoxLayout* vblayout;
    QGridLayout* glayout;
    void setQGroup();
    void setScrollArea();

    void setwidge();
private slots:
    void setwidgeSlots();
public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void setQFrame();
    void setQdockWidge();
};
#endif // WIDGET_H
