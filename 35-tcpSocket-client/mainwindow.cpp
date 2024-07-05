#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("tcp通信客户端");

    QHostInfo info =QHostInfo::fromName(QHostInfo::localHostName());
    QList<QHostAddress> addrs =info.addresses();
    if(!addrs.empty())
    {
        foreach(const QHostAddress& addr ,addrs){
            if(addr.protocol() == QAbstractSocket::IPv4Protocol){
                ui->serverip->addItem(addr.toString());
            }
        }
    }


    client = new QTcpSocket();
    //当 socket 成功连接到服务器时,会发射 connected() 信号。
    connect(client,&QTcpSocket::connected,this,[this](){
        ui->plainTextEdit->appendPlainText("**********已经连接到服务器端**********");
        ui->plainTextEdit->appendPlainText("服务器端ip:"+client->peerAddress().toString());
        ui->plainTextEdit->appendPlainText("服务器端port:"+QString::number(client->peerPort()));
        ui->tcpconnect->setEnabled(false);
        ui->tcpclose->setEnabled(true);

    });
    //当 socket 与服务器断开连接时,会发射 disconnected() 信号。
    connect(client,&QTcpSocket::disconnected,this,[this](){
        ui->plainTextEdit->appendPlainText("**********已断开与服务器端的连接**********");
        client->close();
        ui->tcpconnect->setEnabled(true);
        ui->tcpclose->setEnabled(false);

    });
    //当 socket 有新的数据可读时,会发射 readyRead() 信号。
    connect(client,&QTcpSocket::readyRead,this,[this](){
            while(client->canReadLine()){
                ui->plainTextEdit->appendPlainText("[in]:"+client->readLine());
            }
    });

}

MainWindow::~MainWindow()
{
    delete ui;
}

\

void MainWindow::on_send_clicked()
{
    QString msg=ui->lineEdit->text();
    ui->plainTextEdit->appendPlainText("[out]:"+msg);
    ui->lineEdit->clear();
    client->write(msg.toUtf8()+'\n');

}

void MainWindow::on_tcpconnect_clicked()
{
    QString ip=ui->serverip->currentText();
    quint16 port =ui->serverport->value();

    client->connectToHost(ip,port);
    if (!client->waitForConnected(3000)) {// 5s 连接超时处理逻辑
        ui->plainTextEdit->appendPlainText("连接超时，请检查服务器ip和port是否正确.");
    }

}

void MainWindow::on_tcpclose_clicked()
{

    if(client->state() ==QAbstractSocket::ConnectedState) client->disconnectFromHost(); //这里首先检查 tcpclient 对象的当前连接状态。
    ui->tcpconnect->setEnabled(true);
    ui->tcpclose->setEnabled(false);

}
// 在应用程序退出或客户端断开连接时 点关闭窗口
void MainWindow::closeEvent(QCloseEvent* event) {
    // 1. 断开与服务器的连接
    if (client->state() == QAbstractSocket::ConnectedState) {
        client->disconnectFromHost();
    }

    qDebug()<<"closeEvent";
    // 2. 释放 QTcpSocket 对象
    client->deleteLater();

    // 允许窗口关闭
    event->accept();
}
