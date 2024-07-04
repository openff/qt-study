#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    setGeometry(200,200,700,400);

}

Dialog::~Dialog()
{
    delete ui;
}


void Dialog::on_pushButton_clicked() //写
{
    QDomDocument domd;
    //头部处理命令
    QDomProcessingInstruction version=domd.createProcessingInstruction("xml","version = \"1.0\" encoding = \"GB2312\"");
    domd.appendChild(version);

    //顶层节点
    QDomElement item =domd.createElement("factory");
    domd.appendChild(item);
    //二级节点
    QDomElement item2=domd.createElement("workers");
    item.appendChild(item2);
    {
        QDomElement item31 =domd.createElement("wid");  //节点
        QDomText domtext31 =domd.createTextNode("wwid");    //内容
        domtext31.setData(ui->lineEdit->text());
        item31.appendChild(domtext31);
        item2.appendChild(item31);

        QDomElement item32 =domd.createElement("wname");  //节点
        QDomText domtext32 =domd.createTextNode("wwname");    //内容
        domtext32.setData(ui->lineEdit_2->text());
        item32.appendChild(domtext32);
        item2.appendChild(item32);

        QDomElement item33 =domd.createElement("wsex");  //节点
        QDomText domtext33 =domd.createTextNode("");    //内容
        domtext33.setData(ui->lineEdit_3->text());
        item33.appendChild(domtext33);
        item2.appendChild(item33);

        QDomElement item34 =domd.createElement("wage");
        QDomText domtext34 =domd.createTextNode("");    //内容
        domtext34.setData(ui->lineEdit_5->text());
        item34.appendChild(domtext34);
        item2.appendChild(item34);

        QDomElement item35 =domd.createElement("department");
        QDomText domtext35 =domd.createTextNode("");    //内容
        domtext35.setData(ui->lineEdit_4->text());
        item35.appendChild(domtext35);
        item2.appendChild(item35);

        QDomElement item36 =domd.createElement("wmoney");
        QDomText domtext36 =domd.createTextNode("");    //内容
        domtext36.setData(ui->lineEdit_6->text());
        item36.appendChild(domtext36);
        item2.appendChild(item36);
    }


    QFile f("./work.xml");
    if(f.open(QIODevice::WriteOnly | QIODevice::Text)){
        f.write(domd.toString().toLocal8Bit().data());
        f.close();
        QMessageBox::information(this,"写入成功","写入xml文件成功");
    }

}

void Dialog::on_pushButton_2_clicked()//读
{
    QDomDocument dodm;
    //取内容
    QFile f("./work.xml");
    if(f.open(QIODevice::ReadOnly )){
          if(!dodm.setContent(&f)){
              f.close();
              return;
          }
          f.close();
    }
    // 处理 XML 文档 读取顶层
    QDomElement root = dodm.documentElement();
     // 读取第一个二级节点
    QDomNode item = root.firstChild();
    while(!item.isNull()){
        QDomNodeList item2=item.childNodes();
        QString item2name =item.toElement().tagName();
        if(item2name =="workers"){
             //处理二级节点  为workers的数据
            for (int i=0;i< item2.size();i++) {
                //获取当前二级的子类 三级节点
                QDomElement item3 = item2.at(i).toElement();
                // 取出子节点进行比较
                {
                    if(item3.toElement().tagName().compare("wid")==0)
                     {
                         ui->lineEdit_13->setText(item3.text());
                     }
                     else if(item3.toElement().tagName().compare("wname")==0)
                     {
                         ui->lineEdit_14->setText(item3.text());
                     }
                     else if(item3.toElement().tagName().compare("wsex")==0)
                     {
                         ui->lineEdit_15->setText(item3.text());
                     }
                     else if(item3.toElement().tagName().compare("wage")==0)
                     {
                         ui->lineEdit_16->setText(item3.text());
                     }
                     else if(item3.toElement().tagName().compare("department")==0)
                     {
                         ui->lineEdit_17->setText(item3.text());
                     }
                     else if(item3.toElement().tagName().compare("wmoney")==0)
                     {
                         ui->lineEdit_18->setText(item3.text());
                     }
                }
            }
        }
        item=item.nextSibling(); // 读取下一个二级
    }
}
