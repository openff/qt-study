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


void Dialog::on_pushButton_2_clicked() //获取ip/主机名称
{
    QString localname = QHostInfo::localHostName();
    ui->lineEdit->setText(localname);
    QHostInfo info = QHostInfo::fromName(localname);
    QList<QHostAddress> ipaddr = info.addresses();
    foreach(const QHostAddress& addr,ipaddr)
    {
        if(addr.protocol() == QAbstractSocket::IPv4Protocol){
            qDebug()<<"IPv4 address:"<<addr.toString();
            ui->lineEdit_2->setText(addr.toString());
        }else if(addr.protocol() == QAbstractSocket::IPv6Protocol){
            qDebug()<<"IPv6 address:"<<addr.toString();
        }
    }

}

void Dialog::on_pushButton_clicked() //获取详细信息
{

    //枚举所有的网络接口,然后获取每个接口的IP地址条目,同样区分IPv4和IPv6地址进行输出。
    QList<QNetworkInterface> netinterface = QNetworkInterface::allInterfaces();
    QString result;
    for (int i=0;i<netinterface.size();i++) { //遍历所有网络接口
        QNetworkInterface interface=netinterface.at(i);
        result+="设备名称："+interface.name()+"\n";      // 返回网络接口的名称,如"以太网"或"WLAN"等。
        result+="硬件地址："+interface.hardwareAddress()+"\n";   //获取当前网络接口的硬件地址(MAC地址),
        //从当前网络接口获取所有的地址条目列表。 QNetworkAddressEntry 表示一个IP地址条目,包含IP地址、子网掩码和广播地址等信息。
        QList<QNetworkAddressEntry> entrylist = interface.addressEntries();
        for (int k=0;k<entrylist.size();k++) {
            QNetworkAddressEntry etry =entrylist.at(k);
            result+="Ip地址："+etry.ip().toString()+"\n";
            result+="子网掩码："+etry.netmask().toString()+"\n";
            result+="广播地址："+etry.broadcast().toString()+"\n";

        }
    }
    qDebug()<<"网卡接口全部信息:"<<result;
    QTextEdit *set =new QTextEdit(result,this);
    ui->verticalLayout_3->addWidget(set);
}
