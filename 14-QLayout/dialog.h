#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include<QtDebug>



#include<QTextEdit>
#include<QComboBox>
#include<QLabel>
#include<QGridLayout>
#include<QPushButton>


//2.实现堆栈式界面布局的控件。它可以在一个固定的区域内显示多个界面,并允许用户在这些界面之间进行切换
#include<QStackedWidget>


QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

    void setQLayout();
    void setQLayoutRight();
    void setStackWidget();
private:
    Ui::Dialog *ui;

    QGridLayout* grid;
};
#endif // DIALOG_H
