#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include<QGridLayout>
//标签控件
#include<QLabel>
#include<QImage>
#include<QMessageBox>
#include<QDebug>

//文本浏览控件
#include<QTextBrowser>
#include<QFile>


//显示进度的控件
#include<QProgressBar>


QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    void setLabelImg();
    void setQTextBrowser();
    void setQProgressBar();
    void setLCD();
private:
    Ui::Widget *ui;
    QGridLayout* grid;
};
#endif // WIDGET_H
