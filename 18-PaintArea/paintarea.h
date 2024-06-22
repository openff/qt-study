#ifndef PAINTAREA_H
#define PAINTAREA_H

#include <QWidget>

#include<QPen>
#include<QBrush>
#include<QPainter>



class paintarea : public QWidget
{
    Q_OBJECT

public:
    explicit paintarea(QWidget *parent = nullptr);

    enum shape{LINE,RECT};
    void setBrush(QBrush sh);
    void setPen(QPen sh);
    void setShape(shape sh);
    void setfillrule(Qt::FillRule rle);
    virtual void paintEvent(QPaintEvent *) override;


private:
    shape shp;
    QPen pen;
    QBrush brsh;
    Qt::FillRule fillrle;

signals:

};

#endif // PAINTAREA_H
