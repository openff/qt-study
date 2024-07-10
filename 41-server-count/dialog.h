#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include"writethread.h"
#include"tcpnewconnet.h"

class TcpNewConnet;

QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

public slots:
    void slotsdispFunc();
private slots:
    void on_close_clicked();

    void on_listen_clicked();

private:
    Ui::Dialog *ui;

    int icount; // 统计客户端访问次数
    TcpNewConnet *tcpserver; // 创建服务对象
};
#endif // DIALOG_H
