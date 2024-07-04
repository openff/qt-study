#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

#include <QApplication>
#include<QHostInfo>         //获取主机名和IP地址等基本网络信息
#include<QNetworkInterface> //获取网络接口的详细信息

#include<QTextEdit>
#include<QMessageBox>
#include<QTextEdit>

QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_clicked();

private:
    Ui::Dialog *ui;
};
#endif // DIALOG_H
