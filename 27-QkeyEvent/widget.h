#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>


#include<QKeyEvent>
#include<QPaintEvent>
#include<QPainter>
#include <QPen>
class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    //重写绘图事件
    void paintEvent(QPaintEvent *);
    //键盘事件
    void keyPressEvent(QKeyEvent *);
    //绘画前设置参数
    void Drawpinit();
private:
    QPixmap *pix;   //画板
    QImage img;
    int sx,sy,width,height,step;

    QPixmap *main;  //动点

};
#endif // WIDGET_H
