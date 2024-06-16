#include <QCoreApplication>
#include <QDebug>
#include<QDateTime>
int main(int argc, char *argv[])
{
    //+= append qPrintable arg insert prepend replace sprintf
    QCoreApplication a(argc, argv);
    QString str;
    str = QString("hello");
    str.append(" word");
    str+="!";

    qDebug()<<str;
    qDebug()<<qPrintable(str);

    QString str2 ="function arg is %1 %2";
    str2 = str2.arg("int=3").arg("double=3.33");
    qDebug()<<str2;
    str2.sprintf("function %s %d","qps",3000);
    qDebug()<<str2;
    str2.insert(3," no function ");
    str2.prepend("proj");
    str2.replace(str2.length()-8,strlen("qps 123"),"qps 123");
    qDebug()<<str2;


    //startWitch 开头比较 endwitch contains 包含  toInt compare 比较
    str = "hello word";
    qDebug()<<str.startsWith("Hello",Qt::CaseInsensitive); //true CaseInsensitive   不敏感大小写
    qDebug()<<str.endsWith("Word");       //false

    qDebug()<<str.contains("wo"); //true
    str="12";
    int n = str.toInt();
    qDebug()<<n;


    qDebug()<<str.compare("b"); //> = < -1 0 1

    //char->asiic lower upper datatime
    str="abc ABC";
    QByteArray bytes=str.toUtf8();
    for(auto &data :bytes){
         qDebug()<<int(data);
    }
    QString sct = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    qDebug()<<qPrintable(sct);

    str="ABC efg Hi";
    qDebug()<<str.toLower();
    qDebug()<<str.toUpper();

    return a.exec();
}
