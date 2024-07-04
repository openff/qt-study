#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
    setGeometry(200,200,400,200);
}

Dialog::~Dialog()
{
    delete ui;
}


void Dialog::on_writeJson_clicked() //写入思路：先创建写入数据obj, 再使用Document合并 使用doc对象返回数据
{
   QJsonObject mysql;
   mysql.insert("ip","127.0.0.1");
   mysql.insert("port",121);
   mysql.insert("user","root");
   mysql.insert("pwd","111111");

   QJsonObject app;
   app.insert("version","v1.0");
   app.insert("mysql",mysql);

   QJsonDocument  doc;
   doc.setObject(app);

   QFile file("./app.json");
   if(file.open(QIODevice::WriteOnly)){
       file.write(doc.toJson());
       file.close();
       QMessageBox::information(this,"成功","json写入成功");
   }


}

void Dialog::on_readJson_clicked()//思路：先把文件内容全部读出，再通过中间层doc 取出字符
{
    QFile f("./app.json");
    if(!f.open(QIODevice::ReadOnly | QIODevice::Text)){
       QMessageBox::critical(this,"失败","配置文件未找到");
       exit(100);
    }
    //读文件
    QTextStream in(&f);
    QString sjson =in.readAll();
    f.close();

    // 解析 JSON 数据
    QJsonParseError jsonerror; // 返回JSON解析错误的时候，报告详细错误信息
    QJsonDocument doc = QJsonDocument::fromJson(sjson.toUtf8(),&jsonerror);
    if(doc.isEmpty() && (jsonerror.error != QJsonParseError::NoError)){
       QMessageBox::critical(this,"失败","配置文件 JSON 格式有误");
       exit(100);
    }
    //解析思路：取出obj 然后再取值再tostring
    QString result;
    QJsonObject obj = doc.object();
    QJsonValue ver = obj.value("version");
    result+=ver.toString();
    QJsonValue mysql = obj.value("mysql");
    if(ver.isUndefined() || !ver.isString() || mysql.isUndefined() || !mysql.isObject()){
        qDebug()<<"转换JSON数据错误，请重新检查?";
        QMessageBox::critical(this,"错误","转换JSON数据错误，请重新检查?");
        exit(100);
    }
    QJsonObject mysqlinfo =mysql.toObject(); //可再次检查

    result+=mysqlinfo.value("ip").toString();
    result+=mysqlinfo.value("port").toString();
    result+=mysqlinfo.value("user").toString();
    result+=mysqlinfo.value("pwd").toString();
    qDebug()<<result;
    QMessageBox::information(this,"成功","转换JSON数据:"+result);

}
