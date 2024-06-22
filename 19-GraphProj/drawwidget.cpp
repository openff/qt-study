#include "drawwidget.h"

drawWidget::drawWidget(QWidget *parent) : QWidget(parent)
{
    setAutoFillBackground(true);
    setPalette(QPalette(Qt::white));
    pix = new QPixmap(size());
    pix->fill(Qt::white);

    setMinimumSize(600,400);


}
//在小部件上按下鼠标按钮时会触发 记录按下的位置
void drawWidget::mousePressEvent(QMouseEvent *e){
    start = e->pos();
}
//在小部件上移动鼠标时会触发
void drawWidget::mouseMoveEvent(QMouseEvent *e){
    QPainter * p = new QPainter; //绘制对象

    QPen pen;
    pen.setStyle(static_cast<Qt::PenStyle>(style));
    pen.setWidth(widths);
    pen.setColor(color);

    p->begin(pix);
    p->setPen(pen);
    p->drawLine(start,e->pos());
    p->end(); //结束使用 QPainter。

    start =e->pos(); //更新 start 变量为当前鼠标位置,以便下次绘制时使用。
    update();
}
//小部件需要重新绘制时会触发
void drawWidget::paintEvent(QPaintEvent *e){
    QPainter p(this);
    p.drawPixmap(QPoint(0,0),*pix);//以0.0为基础 绘制*pix对象
}
//小部件大小发生改变时会触发
void drawWidget::resizeEvent(QResizeEvent *e){
    if(height() > pix->height() || width() > pix->width()){
        QPixmap* newpix = new QPixmap(size());
        newpix->fill(Qt::white);
        QPainter p(newpix);
        p.drawPixmap(QPoint(0,0),*pix);
        pix=newpix;
    }

    QWidget::resizeEvent(e);
}
