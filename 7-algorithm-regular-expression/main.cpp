#include <QCoreApplication>
#include <QDebug>
#include<regex>
#include<string>
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    //qAbs  qSwap qRound qMax
    int xmhigth =-165;
    double xwhigth = 166.6;
    qDebug()<<xmhigth<<xwhigth;
    xmhigth =qAbs(xmhigth);
    xwhigth = qRound(xwhigth);
    qDebug()<<xmhigth<<xwhigth <<"max:"<<qMax(xmhigth,int(xwhigth));
    int xmnew=178;
    qSwap(xmhigth,xmnew);
    qDebug()<<xmhigth<<xwhigth;


     std::regex reg("^(13[0-9]|14[01456879]|15[0-35-9]|16[2567]|17[0-8]|18[0-9]|19[0-35-9])\\d{8}$");
     std::string phone = "13543417385";
    if(std::regex_match(phone,reg)){
            qDebug()<<"手机号正确";
    } else {
        qDebug()<<"手机号错误";
    }



    return a.exec();
}
