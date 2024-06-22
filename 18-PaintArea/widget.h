#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include<QLabel>
#include<QComboBox>
#include<QGridLayout>
#include<QDebug>
#include"paintarea.h"

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void setPaintArea();
    paintarea* paint;
};
#endif // WIDGET_H
