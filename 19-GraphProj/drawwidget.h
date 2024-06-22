#ifndef DRAWWIDGET_H
#define DRAWWIDGET_H

#include <QWidget>

#include <QtGui>        //图形用户界面
#include <QMouseEvent> // 鼠标事件
#include <QPaintEvent> // 绘制事件
#include <QResizeEvent> // 实时获取窗口操作等大小
#include <QColor>       //操作颜色
#include <QPixmap>      // 显示图像
#include <QPainter>     //在屏幕上绘制图形和文本
#include <QPalette>     //管理调色板
#include <QPen>     //绘制线条的属性,如颜色、宽度、线型等



class drawWidget : public QWidget
{
    Q_OBJECT
private:
    QPixmap *pix;
    QPoint start,end;
    int style,widths;
    QColor color;
public:
    explicit drawWidget(QWidget *parent = nullptr);

    //在小部件上按下鼠标按钮时会触发 记录按下的位置
    void mousePressEvent(QMouseEvent *);
    //在小部件上移动鼠标时会触发
    void mouseMoveEvent(QMouseEvent *);
    //小部件需要重新绘制时会触发
    void paintEvent(QPaintEvent *);
    //小部件大小发生改变时会触发
    void resizeEvent(QResizeEvent *);




public slots:
    void drawClear(){
        QPixmap  * newpix = new QPixmap(size());
        newpix->fill(Qt::white);
        pix=newpix;
        update();
    }
    void setColor(const QColor &value){
        color = value;
    }
    void setWidths(int value){
        widths=value;
    }
    void setStyle(int value){
        style=value;
    }
signals:

};

#endif // DRAWWIDGET_H
