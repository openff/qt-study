#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
/*
Qt提供4个类处理图像数据：QImage/QPixmap/QBitmap/QPicture。

QImage 是最原始的图像数据类型,可以直接操作像素。
QPixmap 是优化后的图像显示类型,适用于 GUI 应用程序。
QBitmap 是专门用于单色图像的 QPixmap 子类。
QPicture 记录和重放绘图指令序列,用于矢量图形。
*/
#include<QImage>
#include<QMouseEvent>
#include<QEvent>
#include<QBoxLayout>
#include<QLabel>


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:
    QLabel *jpg1;
    QLabel *jpg2;
    QLabel *jpg3,*status;
    QImage img1;
    QImage img2;
    QImage img3;



public slots:
    //QObject* obj: 事件发生的目标对象。QEvent* event: 正在被处理的事件对象。
    bool eventFilter(QObject*,QEvent*) override ;

};
#endif // MAINWINDOW_H
