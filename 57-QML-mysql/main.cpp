#include <QCoreApplication>
#include <QtSql>
#include <QDebug>
#include <QSqlDatabase> //sql驱动基础
#include <QSqlQuery>//sql查询相关
#include <QSqlError>//sql输出错误

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    qDebug() << QSqlDatabase::drivers();
    // 创建数据库连接
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("8.138.158.34");
    db.setDatabaseName("test");
    db.setUserName("root");
    db.setPassword("b241975b108ff92f");
    db.setPort(3306);


    // 打开数据库连接
    if (!db.open())
    {
        qDebug() << "MySQL 数据库连接失败:" << db.lastError();
        return 1;
    }

    qDebug() << "MySQL 数据库连接成功!";

    // 执行 SQL 查询
    QSqlQuery query;
    if (query.exec("SELECT * FROM emp"))
    {
        while (query.next())
        {
            int id = query.value(0).toInt();
            QString name = query.value(1).toString();
            QString department = query.value(2).toString();
            QString salary = query.value(3).toString();
            QString hiredate = query.value(4).toString();

            qDebug() << "ID:" << id << ", Name:" << name<< "department:" << department<< "salary:" << salary<< "hiredate:" << hiredate;
        }
    }
    else
    {
        qDebug() << "SQL 查询失败:" << db.lastError();
    }

    // 关闭数据库连接
    db.close();

    return a.exec();
}
