#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include<QtNetwork> //此模块提供开发TCP/IP客户端和服务器的类
#include<QTcpServer> // 专门用于建立TCP连接并传输数据信息
#include<QTcpSocket>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_startServer_clicked();

    void on_stopServer_clicked();

    void on_sendmsg_clicked();

    void ConnectCallback();

protected:
    //QWidget 类的一个虚拟成员函数 当一个窗口部件(widget)即将关闭时,该函数会被自动调用。
    void closeEvent(QCloseEvent *event) override;
private:
    Ui::MainWindow *ui;
    QTcpServer* tcpServer; //它负责监听指定的 IP 地址和端口,并在有新的客户端连接时发出 newConnection() 信号。
    QTcpSocket* tcpSocket; //它代表一个与服务端建立的 TCP 连接。

};
#endif // MAINWINDOW_H
