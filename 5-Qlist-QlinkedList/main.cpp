#include <QCoreApplication>
#include<QDebug>
#include<QList>
#include<QLinkedList>
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    //QList:for(:) for(begin)读写 for(const_iter)只读 insert appand at contains replace remove
    QList <int > vecList;
    for(int i =0 ; i <10;i++)
    {
        vecList.insert(i,i+i);
    }
    qDebug()<<vecList;
    for(auto &data:vecList){
        qDebug()<<data;
    }

    for(auto it=vecList.begin();it!=vecList.end();++it){
        *it+=5;
    }
    qDebug()<<vecList;
    for(auto it = vecList.constBegin();it!=vecList.constEnd();++it){
        qDebug()<<*it;
    }

    vecList.append(100);
    qDebug()<<vecList.at(5)<<"  "<<vecList.contains(100);
    vecList.replace(5,22);
    qDebug()<<vecList.at(5);
    vecList.removeAt(5);qDebug()<<vecList.at(5);


    //QLinkedList 类似QList arg for(begin) for(const_begin)
    QLinkedList<QString > lrlist;

    for(int i=0;i<13;i++)
        lrlist<<QString("%1 %2").arg("month:").arg(i);

    for(auto it = lrlist.constBegin();it != lrlist.constEnd();it++){
        qDebug()<<*it;
    }


    return a.exec();
}
