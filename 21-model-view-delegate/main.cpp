#include "mainwindow.h"
#include"modleextend.h"
#include <QApplication>
#include<QTableView>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    modleextend modle;

       QTableView view;
       view.setModel(&modle);
       view.setWindowTitle("ModelExtended模型扩展--测试操作");

       view.resize(500,300);

       view.show(); // 显示表视图
    return a.exec();
}
