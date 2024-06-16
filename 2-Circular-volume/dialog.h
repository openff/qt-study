#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

#include<QLabel>
#include<QLineEdit>
#include<QPushButton>
#include <QGridLayout>
QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private:
    Ui::Dialog *ui;
    QLabel *lab1,*lab2;
    QPushButton *qpb;
    QLineEdit *qle;

private slots:
    void calcBallVolume();
};
#endif // DIALOG_H
