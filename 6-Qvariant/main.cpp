#include <QCoreApplication>
#include<QVariant>
#include<QDateTime>
#include<QtDebug>
#include<QMap>
#include<QStringList>

// In your .cpp file
struct Node {
    int x;
    int y;
    QString name;
};

Q_DECLARE_METATYPE(Node)

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    //QVariant 输出：转换类型输出 转换函数：qvariant_cast<myStruct>(this);  this.type  this.toXXX
    QVariant qvar;
    qvar="巧克力饼干";
    if(qvar.type() == QVariant::String)
         qDebug()<<qvar.toString();
    qvar=8.99;
    if(qvar.type() == QVariant::Double)
        qDebug()<<qPrintable( qvar.toString());
    qvar=50;
    if(qvar.type() == QVariant::Int)
          qDebug()<<qvar.toInt();

    QMap<QString,QVariant> mqvar;
    mqvar.insert("name","张三");
    mqvar.insert("age",18);
    mqvar.insert("higth",1.62);
    for(auto it = mqvar.constBegin();it != mqvar.constEnd();++it)
        qDebug()<<it.key()<<it.value()<<"  " <<it.value().toString();


    QStringList qStrList;
    qStrList<<"A:我是a"<<"B:我是b"<<"C:我是c"<<"D:我是d";
    qStrList.insert(qStrList.count(),"end");
    for(auto it = qStrList.constBegin();it != qStrList.constEnd();++it)
        qDebug()<<*it;

    QVariant qslvar(qStrList);
    if(qslvar.type() == QVariant::StringList)
        for(auto it = qslvar.toStringList().constBegin();it != qslvar.toStringList().constEnd();++it)
            qDebug()<<*it;
    Node push;
    push.x=20;
    push.y=30;
    push.name="上海";

    QVariant temp = QVariant::fromValue(push);
    if(temp.canConvert<Node>()){
        Node pull = temp.value<Node>();
        qDebug()<<pull.x<<pull.y<<pull.name;

        pull = qvariant_cast<Node>(temp);
        qDebug()<<pull.x<<pull.y<<pull.name;
    }

    return a.exec();
}
