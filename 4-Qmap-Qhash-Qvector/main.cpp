#include <QCoreApplication>
#include<QtDebug>
#include<QString>
#include<QMap>
#include<QHash>
#include<QVector>
#include<QList>
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    //QMap: []= insert 重复则覆盖  remove contains  select:  javaiter STLiter   keys values
    QMap<QString,qint32> rbt;
    rbt["nihao"]=1;
    rbt["age"]=18;
    rbt.insert("sex",0);
    qDebug()<<rbt;
    rbt.remove("age");
    qDebug()<<rbt<<"  "<<rbt.contains("age");

    //select javaiter STLiter
    QMapIterator<QString,int> javait(rbt);
    while (javait.hasNext()) {
        javait.next();
        qDebug()<<javait.key()<<javait.value();
    }

    QMap<QString,int>::const_iterator Stlit=rbt.constBegin();
    while (Stlit != rbt.constEnd()) {
        qDebug()<<Stlit.key()<<Stlit.value();
        Stlit++;
    }

    //QMap cp数据实例
    QList<QString>keys = rbt.keys();
    QList<int >datas(rbt.values());
    qDebug()<<keys<<datas;

    //QMultiMap 重复无序
    QMultiMap<QString,int>rbts;
    rbts.insertMulti("age",16);
    rbts.insertMulti("lenght",165);
    rbts.insertMulti("age",18);
    rbts.insertMulti("lenght",175);
    rbts.insert("age",20);
    rbts.insert("length",185);
    auto it=rbts.constBegin();
    qDebug()<<rbts;
    while (it != rbts.constEnd()) {
        qDebug() << it.key()<<it.value();
        it++;
    }

    //QHash insert []= remove 与QMap api几乎一样
    //区别：底层红黑树和hash **自定义数据结构时必须实现<和==** <==这两个操作运算符用于比较。2.map有序 hash 无序
    QHash<QString,QString> hash;
    hash.insert("name","xm");
    hash["sex"]="female";
    hash.insert("muliti[]","no");
    hash.remove("sex");
    qDebug()<<hash;

    for(auto it=hash.constBegin();it!=hash.end();it++){
        qDebug()<<it.key()<<it.value();
    }
    //与stl相比 扩容机制比较类似,capaity()+=*1/2，对于大量数据少量扩容
    //操作： << append count [] count contains
    QVector<int> vecDouble;
    vecDouble<<1<<2<<3;
    vecDouble.append(5);
    qDebug()<<vecDouble<<vecDouble.count();
    qDebug()<<vecDouble[2]<<" "<<vecDouble.contains(3);
    return a.exec();
}
