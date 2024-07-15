#include "annimation.h"

annimation::annimation(QWidget *parent) : QWidget(parent)
{
    enter=true;
    leave=false;
    pwidth =0;
    pheight =0;
    oldwidth =0;
    oldheight =0;

    targetwidth =0;
    targetheight =0;

    text.clear();
    img.clear();


    enterAnima =new QPropertyAnimation(this,"");
    enterAnima->setStartValue(0);
    enterAnima->setEndValue(5);
    enterAnima->setDuration(200);
    //当值变动 调用
    QObject::connect(enterAnima,QOverload<const QVariant&>::of(&QPropertyAnimation::valueChanged),
                     this,[this](const QVariant& index){
        int i =index.toInt();
        targetwidth=pwidth+i*5;
        targetheight=pwidth+i*5;
        update();
    });


    leaveAnima =new QPropertyAnimation(this,"");
    leaveAnima->setStartValue(0);
    leaveAnima->setEndValue(5);
    leaveAnima->setDuration(200);
    QObject::connect(leaveAnima,QOverload<const QVariant&>::of(&QPropertyAnimation::valueChanged),
                     this,[this](const QVariant& index){
        int i =index.toInt();
        targetwidth=pwidth-i*5;
        targetheight=pwidth-i*5;
        update();
    });


}

annimation::~annimation(){

    delete enterAnima;
    delete leaveAnima;
}
void annimation::enterEvent(QEvent *event) {
    enter = true;
    leave = false;
    pwidth -=50;
    pheight -=50;
    enterAnima->start(); //值变化

}
void annimation::leaveEvent(QEvent *event) {
    enter = false;
    leave = true;
    pwidth =oldwidth;
    pheight =oldheight;
    enterAnima->start(); //值变化
}
void annimation::paintEvent(QPaintEvent *event) {

    if(img.isEmpty()) return;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing); //使用抗锯齿算法来提高图形的质量。

    QPixmap pix(img);
    // 忽略原始图像的纵横比  使用 "平滑变换"
    pix =pix.scaled(targetwidth,targetheight,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);


    if(enter || leave){
        //按钮中心对齐时的坐标位置
        int x=rect().center().x()-targetwidth/2;
        int y=rect().center().x()-targetheight/2;

        QPoint pint(x,y);
        painter.drawPixmap(pint,pix);
        painter.drawText(QRectF(0,height()-20,width(),20),Qt::AlignCenter,text);
    }
}


void annimation::setText(QString text){
    this->text=text;    update();
}
void annimation::setImg(QString img){

    this->img =img;
    QPixmap pix(img);

    pwidth =pix.width();
    pheight=pix.height();
    oldwidth=pwidth;
    oldheight=pheight;

    targetwidth=pwidth;
    targetheight=pheight;

    update();
}
