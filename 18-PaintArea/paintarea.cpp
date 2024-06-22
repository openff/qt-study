#include "paintarea.h"

paintarea::paintarea(QWidget *parent) : QWidget(parent)
{
    //填充背景颜色
    setPalette(QPalette(Qt::white));
    setAutoFillBackground(true);

    // 设置最小尺寸
    setMinimumSize(410,410);


}
void paintarea::setShape(shape sh)  // 此函数实现绘制形状
{
    shp=sh;
    update();
}

void paintarea::setPen(QPen sh)
{
    pen=sh;
    update();
}

void paintarea::setBrush(QBrush sh)
{
    brsh=sh;
    update();

}
void paintarea::paintEvent(QPaintEvent *event) // 重绘事件
{
    QPainter p(this);
    p.setPen(pen);
    p.setBrush(brsh);

    QRect rect(55,110,290,180);

    switch (shp) {
    case paintarea::shape::LINE: // 直线
        p.drawLine(rect.topLeft(),rect.bottomRight());
        break;
    case paintarea::shape::RECT: // 矩形
         p.drawRect(rect);
        break;
    default:
        break;
    }
}

void paintarea::setfillrule(Qt::FillRule rle) // 填充规则
{
    fillrle=rle;
    update(); // 重新绘制区域窗体

}
