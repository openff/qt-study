#ifndef WIDGET_H
#define WIDGET_H
#include"pixmapitem.h"

#include <QWidget>
//视图管理场景 场景管理图元    视图 > 场景 > 图元
#include<QGraphicsScene>
#include<QGraphicsView>
#include<QFrame>
#include<QGridLayout>
#include<QSlider>
#include<cmath>
#include<QGroupBox>



class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    void setGrraphics();
    void setGrraphicsRight();
private:
    int angle;// 角度
    qreal  scale,lean;// 缩放 倾斜

    QGraphicsView* view;
    QFrame* frame;
    pixmapItem *pix;

};
#endif // WIDGET_H
