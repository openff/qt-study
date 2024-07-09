#include <QCoreApplication>

#include"seller.h"
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    int tickets =100;
    QMutex mtx;
    seller* t1 =new seller(&tickets,&mtx);
    seller* t2 =new seller(&tickets,&mtx);
    seller* t3 =new seller(&tickets,&mtx);

    t1->setObjectName("Thread 1");
    t2->setObjectName("Thread 2");
    t3->setObjectName("Thread 3");

    //设置线程完成信号与主线程进行连接,主线程知道子线程任务结束。
    QObject::connect(t1, &seller::finished, t1, &seller::quit);
    QObject::connect(t2, &seller::finished, t2, &seller::quit);
    QObject::connect(t3, &seller::finished, t3, &seller::quit);
   //线程对象在离开线程后删除,但不代表线程任务真正完成。
    QObject::connect(t1, &seller::finished, t1, &seller::deleteLater);
    QObject::connect(t2, &seller::finished, t2, &seller::deleteLater);
    QObject::connect(t3, &seller::finished, t3, &seller::deleteLater);
    //线程对象在离开线程 结束应用的通知
    QObject::connect(t1, &seller::finished, &a, &QCoreApplication::quit);
    QObject::connect(t2, &seller::finished, &a, &QCoreApplication::quit);
    QObject::connect(t3, &seller::finished, &a, &QCoreApplication::quit);

    //start与run的区别：调用run()直接在当前线程执行任务代码。 start()用于启动一个线程,将任务移动到新线程运行。它会调用run()函数,但run()此时会在新线程的上下文中执行。
    t1->start();
    t2->start();
    t3->start();

    t1->wait();
    t2->wait();
    t3->wait();
    return a.exec();
}
