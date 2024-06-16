#include "dialog.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Dialog w;
    w.setWindowTitle("第一个程序 计算圆球体积");
    w.show();
    return a.exec();
}
