#ifndef ANNIMATION_H
#define ANNIMATION_H

#include <QWidget>
#include<QVariant>
class QPropertyAnimation;

#include<QDebug>
#include<QPainter>
#include<QPropertyAnimation>


class annimation : public QWidget
{
    Q_OBJECT
public:
    explicit annimation(QWidget *parent = nullptr);
    ~annimation();

protected:
    //进入 离开 重绘
    void enterEvent(QEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;


private:
    bool  enter;
    bool leave;
    int pwidth;
    int pheight;
    int oldwidth;
    int oldheight;

    int targetwidth;
    int  targetheight;

    QString text;
    QString img;


    QPropertyAnimation* enterAnima;
    QPropertyAnimation* leaveAnima;


public:
    void setText(QString text);
    void setImg(QString img);




};

#endif // ANNIMATION_H
