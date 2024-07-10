#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

#include<QTcpSocket>
#include<QAbstractSocket>
#include<QtNetwork>
#include<QMessageBox>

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
    void on_request_clicked();

    void on_close_clicked();

private:
    Ui::Dialog *ui;
    QTcpSocket* clientSocket;

};
#endif // DIALOG_H
