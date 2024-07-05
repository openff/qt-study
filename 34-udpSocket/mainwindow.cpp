#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //获取当前主机ip  放到ip选项栏
    QHostInfo info =QHostInfo::fromName(QHostInfo::localHostName());
    QList<QHostAddress> addrs=info.addresses();
    if(!addrs.empty()){
        foreach(const QHostAddress& addr,addrs){
            if(addr.protocol()==QAbstractSocket::IPv4Protocol){
                ui->plainTextEdit->appendPlainText("本机当前ipv4:"+addr.toString());
                ui->tarip->addItem(addr.toString());
            }
        }
    }


    udpsocket=new QUdpSocket(this);

    ui->pushButton->setEnabled(true);
    ui->pushButton_3->setEnabled(false);

    //用作消息到达 处理消息
    // QObject::connect(udpsocket,SIGNAL(readyRead()),this,SLOT(UdpSockerRecvData())); 老版本Qt4.0语法糖 5.0弃用但是仍然可使用

    //QObject::connect(udpsocket,SIGNAL(QUdpSocket::readyRead()),this,SLOT(MainWindow::UdpSockerRecvData())); 新版本5.0 误区点
    //新版本5.0
    QObject:: connect(udpsocket, &QUdpSocket::readyRead, this, &MainWindow::UdpSockerRecvData);
}
void MainWindow::UdpSockerRecvData(){
    while(udpsocket->hasPendingDatagrams())
       {
           QByteArray datagrams;

           datagrams.resize(udpsocket->pendingDatagramSize());

           QHostAddress paddress;
           quint16 pport;

           // 通过readDatagram()此函数读取数据报，
           udpsocket->readDatagram(datagrams.data(),datagrams.size(),&paddress,&pport);

           QString strs=datagrams.data();
           QString peer="[From:"+paddress.toString()+":"+QString::number(pport)+"]:";

           ui->plainTextEdit->appendPlainText(peer+strs);

           qDebug()<<"UdpSockerRecvData:"<<peer;
       }
}

MainWindow::~MainWindow()
{
    delete ui;
    udpsocket->close();
    delete udpsocket;
}


void MainWindow::on_pushButton_clicked()//绑定端口
{
    QString ip=ui->tarip->currentText();
    qint16 port =ui->curport->value();

    if(udpsocket->bind(QHostAddress(ip),port)){
        ui->plainTextEdit->appendPlainText("**********绑定成功**********");
        ui->plainTextEdit->appendPlainText("$$$$$$$$$$绑定端口$$$$$$$$$$："+QString::number(udpsocket->localPort()));
        ui->pushButton->setEnabled(false);
        ui->pushButton_3->setEnabled(true);
        qDebug()<<"绑定端口:"<<port;

    }else ui->plainTextEdit->appendPlainText("**********绑定失败**********");
}

void MainWindow::on_pushButton_3_clicked()//解除绑定端口
{
    qDebug()<<"解除绑定端口:"<<udpsocket->localPort();
    udpsocket->abort();
    ui->pushButton->setEnabled(true);
    ui->pushButton_3->setEnabled(false);
    ui->plainTextEdit->appendPlainText("**********已经停止服务**********");
}

void MainWindow::on_pushButton_2_clicked()//发送数据
{
     // 获取目标IP地址 端口 发送消息内容
    QString targetip=ui->tarip->currentText();
    uint16_t targetport =ui->tarport->value();
    QString msg =ui->editmsg->text();
    qDebug()<<"发送数据:"<<targetip<<targetport;
    QByteArray send =msg.toUtf8();
    // 发送数据报信息
    udpsocket->writeDatagram(send,QHostAddress(targetip),targetport);
    ui->plainTextEdit->appendPlainText("[out]："+msg);
    ui->editmsg->clear();
}

void MainWindow::on_pushButton_4_clicked()//广播发送
{
    qint16 tarport =ui->tarport->value();
    QString msg =ui->editmsg->text();
    QByteArray send =msg.toUtf8();

    udpsocket->writeDatagram(send,QHostAddress::Broadcast,tarport);
    ui->plainTextEdit->appendPlainText("[broadcast out]："+msg);
    ui->editmsg->clear();

    ui->editmsg->setFocus(); // 将光标焦点定位到编辑框控件
}
