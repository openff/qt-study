#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
}

Dialog::~Dialog()
{
    delete ui;
}


void Dialog::on_pushButton_2_clicked() //查询dns
{
    QString name =ui->lineEdit->text();
    ui->plainTextEdit->appendPlainText("正在查询的主机信息："+name);
    QHostInfo info =QHostInfo::fromName(name);
    QList<QHostAddress> addrs = info.addresses();
    for (int i=0;i<addrs.size();i++) {
        QHostAddress addr =addrs.at(i);
        QString proto;
        switch (addr.protocol()) {
            case QAbstractSocket::IPv4Protocol:
                    proto+= "IPv4 Protocol";break;
            case QAbstractSocket::IPv6Protocol:
                 proto+= "IPv6 Protocol";break;
            case QAbstractSocket::AnyIPProtocol:
                 proto+= "Any IP Protocol";break;
            default:
                 proto+= "Unknown Network Layer Protocol";
        }
        ui->plainTextEdit->appendPlainText("协议类型："+proto);
        ui->plainTextEdit->appendPlainText("主机IP地址: "+addr.toString());
    }

}

void Dialog::on_pushButton_clicked() //清空
{
    ui->plainTextEdit->clear();
}
