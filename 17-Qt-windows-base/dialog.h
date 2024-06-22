#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

#include<QLabel>
#include<QGridLayout>

QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

    void setWindowsBase();
    void updateWindowInfo();

    //重写 resizeEvent() 和 moveEvent() 函数 实现实时性
    void resizeEvent(QResizeEvent *event);
    void moveEvent(QMoveEvent *event);

    QLabel* widthv;
    QLabel* heightv;
    QLabel* sizev;
    QLabel* Geometryv;
    QLabel* rectv;
private:
    Ui::Dialog *ui;
};
#endif // DIALOG_H
