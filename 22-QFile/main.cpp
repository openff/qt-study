#include <QCoreApplication>
#include<QFile>
#include<QIODevice>
#include<QTextStream>
#include<QDataStream>
#include<QDebug>
/*
打开和关闭文件:
bool open(OpenMode mode): 以指定的模式打开文件。
void close(): 关闭文件。
读写文件数据:
qint64 read(char *data, qint64 maxSize): 从文件中读取数据到缓冲区。
qint64 write(const char *data, qint64 size): 将缓冲区中的数据写入到文件。
bool flush(): 将缓冲区中的数据立即写入文件。
文件定位:
qint64 pos() const: 返回当前文件指针的位置。
bool seek(qint64 pos): 将文件指针移动到指定位置。
bool atEnd() const: 判断是否已经到达文件末尾。
文件操作:
bool exists(const QString &fileName): 检查指定文件是否存在。
bool remove(const QString &fileName): 删除指定文件。
bool rename(const QString &oldName, const QString &newName): 重命名文件。
bool copy(const QString &fileName, const QString &newName): 复制文件。
文件信息:
QString fileName() const: 返回文件名。
qint64 size() const: 返回文件大小。
QFileDevice::Permissions permissions() const: 返回文件权限。
bool setPermissions(QFileDevice::Permissions permissions): 设置文件权限。
错误处理:
bool error() const: 返回最后一个错误的类型。
void unsetError(): 清除错误状态。
其他功能:
bool link(const QString &fileName, const QString &linkName): 创建文件链接。
bool symLink(const QString &fileName, const QString &linkName): 创建符号链接。
bool setFileName(const QString &name): 设置文件名。

使用流式读写文件虽然可以简化代码,但在某些特定场景下,可能需要考虑直接使用底层文件操作API以获得更好的性能和控制。
POSIX标准的open()、read()、write()、close()等函数。这种方式可以提供更高的性能和灵活性,但同时也需要开发者自行处理数据格式转换、错误处理等细节。
*/
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QFile f("./test.in");

    if(!f.open(QIODevice::WriteOnly ))
        return a.exec();
    /*
    数据读写2种方式 不能同时混合使用
    QTextStream处理文本数据,以Unicode文本的形式读写数据。
    QDataStream处理二进制数据,以平台无关的二进制格式读写数据。
    */
    QTextStream tstr(&f);

    //文件写入操作 << >>
    tstr<<"ip:127.0.0.1 ";
    tstr<<"port:28"<<"\n";
    f.write("ip:127.0.0.2 ",qstrlen("ip:127.0.0.2 ")); //使用write性能更高，更接近底层。
    f.write("port:28 \t ",qstrlen("port:28 \t "));

    tstr<<"ip:127.0.0.3 ";
    tstr<<"port:28";
    f.flush();
    f.close();

    //文件读取
    if(!f.open(QIODevice::ReadOnly | QIODevice::Text ))
        return a.exec();

    tstr.setDevice(&f);
    QString line =tstr.readLine();

    while(!line.isNull()){
        qDebug()<<line;
        line=tstr.readLine();

    }

    f.close();

    //下面演示关于二进制读写取
    if(!f.open(QIODevice::WriteOnly )) return a.exec();
    QDataStream bstr(&f);
    bstr<<QString("这是数据流qwhe123 =/*-")<<1234<<true;
    f.flush();
    f.close();


    if(!f.open(QIODevice::ReadOnly | QIODevice::Text)) return a.exec();
    QString stringValue;
    int intValue;
    bool boolValue;

    bstr >> stringValue >> intValue >> boolValue;
    qDebug() << "Read data:";
    qDebug() << "Integer value:" << intValue;
    qDebug() << "Boolean value:" << boolValue;
    qDebug() << "String value:" << stringValue;
    f.flush();
    f.close();


    return a.exec();
}
