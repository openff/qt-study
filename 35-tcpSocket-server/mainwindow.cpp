#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("TCP通讯服务端");
    //获取主机名和ip地址
    QHostInfo info =QHostInfo::fromName(QHostInfo::localHostName());
    QList<QHostAddress> addrs=info.addresses();

    if(!addrs.empty()){
        foreach(const QHostAddress & addr,addrs){
            if(addr.protocol()==QAbstractSocket::IPv4Protocol){
                ui->serverip->addItem(addr.toString());
            }
        }
    }

    tcpServer=new QTcpServer(this);
    //注册新连接回调 表示有新的客户端连接到达服务器。
    connect(tcpServer,&QTcpServer::newConnection,this,&MainWindow::ConnectCallback);

}

void MainWindow::ConnectCallback(){ //连接到达
    tcpSocket = tcpServer->nextPendingConnection();

    //连接成功后回调 表示当前 TCP 连接已经成功建立。
    auto clientconnect=[this](){
        // 客户端连接
        ui->plainTextEdit->appendPlainText("**********客户端socket连接成功**********");
        ui->plainTextEdit->appendPlainText("**********peer address:"+tcpSocket->peerAddress().toString());
        ui->plainTextEdit->appendPlainText("**********peer port:"+QString::number(tcpSocket->peerPort()));
    };
    connect(tcpSocket,&QTcpSocket::connected,this,clientconnect);
    clientconnect(); //因为当前连接已经到达了 所有手动调用一次


    //读前回调 当 tcpSocket 有数据可读时,该信号会被触发
    connect(tcpSocket,&QTcpSocket::readyRead,this,[this](){
        while(tcpSocket->canReadLine()){
            QString result = "ip:%1 prot:%2 in:%3 ";
            result = result.arg(tcpSocket->peerAddress().toString())
                          .arg(QString::number(tcpSocket->peerPort()))
                          .arg(QString(tcpSocket->readLine()));

            ui->plainTextEdit->appendPlainText(result);
        }
    });

    //错误回调  当 tcpSocket 发生错误时,该信号会被触发
    connect(tcpSocket, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::error),this, [this](QAbstractSocket::SocketError error) {
           // ui->plainTextEdit->appendPlainText("Socket error:" + error + tcpSocket->errorString());
    });

    //当套接字的连接状态发生变化时,该信号会被触发,并且会传递一个 QAbstractSocket::SocketState 类型的参数,表示当前的连接状态。
    connect(tcpSocket,QOverload<QAbstractSocket::SocketState>::of(&QTcpSocket::stateChanged),this,
            [this](QTcpSocket::SocketState state){
       // ui->plainTextEdit->appendPlainText("套接字状态变更：" + state);

    });

    //断开连接 fin位确认 回调
    connect(tcpSocket,&QTcpSocket::disconnected,this,[this](){
        // 客户端断开连接
        QString result = "**********客户端socket断开连接[ip:%1,prot:%2,]";
        result = result.arg(tcpSocket->peerAddress().toString())
                      .arg(QString::number(tcpSocket->peerPort()));
        ui->plainTextEdit->appendPlainText(result);
        tcpSocket->deleteLater();
    });
}
MainWindow::~MainWindow()
{
    delete ui;
    if(tcpServer->isListening()){
        // 关闭TCP服务器
        tcpServer->close();
        tcpServer->deleteLater(); //最终关闭
        qDebug() << "TCP server MainWindow.";
    }
}
void MainWindow::closeEvent(QCloseEvent *e){ //关闭窗口
    //关闭close
    MainWindow::on_stopServer_clicked();
    e->accept(); //允许窗口完成关闭操作。
}

void MainWindow::on_startServer_clicked()
{
    QString ip(ui->serverip->currentText());
    uint16_t port =ui->serverport->value();

    tcpServer->listen(QHostAddress(ip),port);
    ui->plainTextEdit->appendPlainText("$$$$$$$$$$开始监听$$$$$$$$$$");
    ui->plainTextEdit->appendPlainText("服务器地址:"+tcpServer->serverAddress().toString());
    ui->plainTextEdit->appendPlainText("服务器端口:"+QString::number(tcpServer->serverPort()));
    ui->startServer->setEnabled(false);
    ui->stopServer->setEnabled(true);

}

void MainWindow::on_stopServer_clicked() //关闭tcpserver
{
    //先关闭所有socket
    if(!tcpSocket){
        tcpSocket->disconnect(); //用于断开 QTcpSocket 对象的所有信号与槽的连接。
        tcpSocket->close();      //它会向对端发送 FIN 数据包,并等待对端的确认,完成 TCP 连接的正常关闭过程。
        //fin回调 已调用 tcpSocket->deleteLater(); //它不会立即删除对象,而是将其标记为待删除状态,等到当前事件循环结束后再执行删除操作。

    }
    if(tcpServer->isListening())
    {
        tcpServer->close();
         //不调用 deleteLater 为了下次再次开启
        ui->startServer->setEnabled(true);
        ui->stopServer->setEnabled(false);
        ui->plainTextEdit->clear();
    }


}

void MainWindow::on_sendmsg_clicked()
{

    QString msg =ui->lineEdit->text();

    ui->lineEdit->clear();
    ui->plainTextEdit->appendPlainText("[out]:"+msg);
    tcpSocket->write(msg.toUtf8()+'\n');

}
