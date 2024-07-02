#include <QCoreApplication>
//QDir 用于操作路径名、访问有关路径和文件的信息以及操作底层文件系统。它也可以用来访问Qt的.
#include<QDir>
#include<qdebug.h>
/*
QDir::separator()是Qt中的一个静态函数,它返回当前操作系统使用的目录分隔符。
在不同的操作系统上,目录路径的分隔符是不同的:
Windows 系统使用反斜杠 \ 作为分隔符。
Unix 系统和 macOS 使用正斜杠 / 作为分隔符。

*/
std::tuple<char, qint64> GetDirType(qint64 qsize){
    char utype='B';
    qint64 currentdirsize=qsize;

    if(currentdirsize>1024)
    {
        currentdirsize=currentdirsize/1024;
        utype='K';
        if(currentdirsize>1024)
        {
            currentdirsize=currentdirsize/1024;
            utype='M';
            if(currentdirsize>1024)
            {
                currentdirsize=currentdirsize/1024;
                utype='G';
                if(currentdirsize>1024)
                {
                    currentdirsize=currentdirsize/1024;
                    utype='T';
                }
            }
        }
    }

     return std::make_tuple(utype, currentdirsize);
}
std::tuple<char, qint64> GetDirFileSize(const QString &path){
    QDir dir(path);
    qint64 qsize=0;
    //获取path目录下的文件
    foreach(QFileInfo info,dir.entryInfoList(QDir::Files)){
        qsize+=info.size();
    }
    return GetDirType(qsize);
}

qint64  GetDirFileSizeSet(const QString &path){
    QDir dir(path);
    qint64 qsize=0;
    //获取path目录下的文件
    foreach(QFileInfo info,dir.entryInfoList(QDir::Files)){
        qsize+=info.size();
    }
    //用于递归计算目录及其子目录下所有文件的总大小 QDir::Dirs 表示只包含目录, QDir::NoDotAndDotDot 表示排除 "." 和 ".." 这两个特殊目录。
    foreach(QString dpath,dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot)){
        //qpath+QDir::separator()+sDir拼接了当前目录路径和子目录名称,形成了子目录的完整路径。

        qsize+= GetDirFileSizeSet(path+QDir::separator()+dpath);
    }

    return qsize;
}
std::tuple<char, qint64>  GetDirFileSizeF(const QString &path){
    qint64 qsize = GetDirFileSizeSet(path);

     return GetDirType(qsize);;
}
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QString str= QDir::currentPath();
    auto file = GetDirFileSize(str);
    qDebug()<<str<<"文件总大小："<<std::get<1>(file)<<std::get<0>(file);
    auto f = GetDirFileSizeF(str);
    qDebug()<<str<<"文件集合总大小："<<std::get<1>(f)<<std::get<0>(f);

    return a.exec();
}
