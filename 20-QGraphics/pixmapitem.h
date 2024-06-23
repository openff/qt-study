#ifndef PIXMAPITEM_H
#define PIXMAPITEM_H

#include<QGraphicsItem>
#include<QPixmap>
#include<QPainter>


class pixmapItem : public QGraphicsItem
{
public:
    pixmapItem(QPixmap* p){
        pix=*p;
    }
private:
    QPixmap pix;
public:
    //返回图元的外接矩形,也就是图元所占据的区域大小
    QRectF boundingRect() const override{
        //x y w h
        return QRectF(-2-pix.width()/2,-2-pix.height()/2,pix.width()+4,pix.height()+4);
    }
    //绘制图元的内容
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override{
        painter->drawPixmap(-pix.width()/2,-pix.height()/2,pix);//x y w h
    }
};

#endif // PIXMAPITEM_H
