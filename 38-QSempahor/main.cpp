#include <QCoreApplication>
#include"seller.h"
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QThread t1,t2,t3; //3个工作人员售票
    /*
     * 空串原因
    t1.setObjectName("Thread1");
    t2.setObjectName("Thread 2");
    t3.setObjectName("Thread 3");
*/
    QSemaphore sem(99); // 33个家庭


    seller* s1 =new seller(&sem);
    s1->moveToThread(&t1);  //开辟新的线程去执行  槽函数也是在新的线程执行

    seller* s2 =new seller(&sem);
    s2->moveToThread(&t2);

    seller* s3 =new seller(&sem);
    s3->moveToThread(&t3);
    //因为class类this 是s对象
    s1->setObjectName("Seller1");
    s2->setObjectName("Seller2");
    s3->setObjectName("Seller3");

    QObject::connect(&t1,&QThread::started,s1,&seller::display);
    QObject::connect(&t2,&QThread::started,s2,&seller::display);
    QObject::connect(&t3,&QThread::started,s3,&seller::display);


    QObject::connect(s1,&seller::emptyTicket,&t1,&QThread::quit);
    QObject::connect(s2,&seller::emptyTicket,&t2,&QThread::quit);
    QObject::connect(s3,&seller::emptyTicket,&t3,&QThread::quit);


    QObject::connect(s1,&seller::emptyTicket,s1,&seller::deleteLater);
    QObject::connect(s2,&seller::emptyTicket,s2,&seller::deleteLater);
    QObject::connect(s3,&seller::emptyTicket,s3,&seller::deleteLater);

    QObject::connect(&t1,&QThread::finished,&t1,&QThread::deleteLater);
    QObject::connect(&t2,&QThread::finished,&t2,&QThread::deleteLater);
    QObject::connect(&t3,&QThread::finished,&t3,&QThread::deleteLater);

    t1.start();
    t2.start();
    t3.start();


    // 等待所有线程完成
    t1.wait();
    t2.wait();
    t3.wait();

    return a.exec();
}
