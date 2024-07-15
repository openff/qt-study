#include <QCoreApplication>

#include<QtSql/QSqlDatabase>
#include<QSqlQuery>

#include<QDebug>
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QSqlDatabase db =QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("D:/VS/sqlite/db/student.db"); //db文件会在运行目录

    if(!db.open()){
        qDebug()<<"SQLite数据库打开失败，请重新检查";
        return 1;
    }

    QSqlQuery query;

    //创建数据表
    query.exec("create table emp(empid int primary key," "empname varchar(20))");
    qDebug()<<"SQLite数据库 创建数据表 成功";
    // 插入记录
    query.exec("insert into emp values(101,'vico')");
    query.exec("insert into emp values(102,'mark')");
    query.exec("insert into emp values(103,'darren')");
    query.exec("insert into emp values(104,'sunny')");
    query.exec("insert into emp values(105,'kitty')");

    qDebug()<<"SQLite数据库 插入记录 成功";
    // 查询数据
    query.exec("SELECT * FROM emp");
    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        qDebug() << "ID:" << id << ", Name:" << name;
    }

    // 关闭数据库连接
    db.close();
    return a.exec();
}
