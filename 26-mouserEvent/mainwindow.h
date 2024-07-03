#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include<QStatusBar> //底部状态栏
#include<QLabel>
#include<QMessageBox>
#include<QMouseEvent>
#include<QImage>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:
    QLabel *status;
    QLabel *mouser;
protected:
    //鼠标移动时被调用
    void mouseMoveEvent(QMouseEvent *e);
    //鼠标按下时被调用
    void mousePressEvent(QMouseEvent *e);
    //鼠标释放时被调用
    void mouseReleaseEvent(QMouseEvent *e);



};
#endif // MAINWINDOW_H
