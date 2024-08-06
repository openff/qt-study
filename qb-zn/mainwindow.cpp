#include "mainwindow.h"
#include "ui_mainwindow.h"

QLogin::QLogin(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("清北智能机器视觉软件");
    this->setGeometry(140,150,1000,400);
    this->setFixedSize(1000,380);


    // 加载原始的 pixmap
    QPixmap originalPixmap(":/login/resource/img/rbt.jpg");

    // 缩放 pixmap 到指定大小
    QSize desiredSize(1000, 500);
    QPixmap scaledPixmap = originalPixmap.scaled(desiredSize, Qt::AspectRatioMode::KeepAspectRatio, Qt::TransformationMode::SmoothTransformation);

    // 将缩放后的 pixmap 显示到 QLabel 或其他 QWidget 上

    ui->labimg->setPixmap(scaledPixmap);
    ui->labimg->setAlignment(Qt::AlignTop);

    QObject::connect(ui->lxwm, &QMenu::triggered, this,[this](QAction* action){
        QDesktopServices::openUrl(QUrl("http://8.138.158.34/"));
    });


    //发送数据
    conn =new QTcpSocket;

    //连接错误回调
    QObject::connect(conn, &QTcpSocket::errorOccurred,
                     this, [this](QAbstractSocket::SocketError error) {
                         // 处理套接字错误

                     });
    // 连接成功回调
    connect(conn, &QTcpSocket::connected, this, [this]() {
       ui->system->setText("连接成功");
    });

    //当 socket 与服务器断开连接时,会发射 disconnected() 信号。
    connect(conn,&QTcpSocket::disconnected,this,[this](){
        ui->system->setText("连接断开");
        //conn->close();
    });
    connect(conn, &QTcpSocket::readyRead, this, [this](){
        QByteArray response = conn->readAll();
        QJsonDocument jsonResponse = QJsonDocument::fromJson(response);
        QJsonObject jsonObject = jsonResponse.object();

        // 解析JSON响应
        QString id = jsonObject["nid"].toString();
        QString pwd = jsonObject["pwd"].toString();
        QString type = jsonObject["type"].toString();

        // 处理JSON响应
        qDebug() << "Message:" << id;
        qDebug() << "Code:" << pwd;
        qDebug() << "Data:" << type;
        if(type == "ok"){
            QMessageBox::information(this,"提示","登录成功");
            ui->system->setText("登录成功");
        }else{
            QMessageBox::critical(this,"提示","登录失败，账号和密码有误");
            ui->system->setText("登录失败，账号和密码有误");
        }

    });

    // 建立连接
    conn->connectToHost("8.138.158.34", 8888);

}

QLogin::~QLogin()
{
    delete ui;
    conn->close();

}

void QLogin::on_pushButton_clicked()//登录实现
{
    // 正在连接的处理逻辑
    ui->system->setText("正在验证信息");
    QString identification =ui->id->text();
    QString pwd= ui->pwd->text();
    QJsonObject jsonObject;
    jsonObject.insert("nid",identification);
    jsonObject.insert("pwd",pwd);


    QJsonObject obj;
    obj.insert("nid","admin");
    obj.insert("pwd","123456");

    // 将 JSON 对象转换为 JSON 文档
    QJsonDocument jsonDocument(jsonObject);
    // 获取压缩后的 JSON 字符串
    QByteArray compactJson = jsonDocument.toJson(QJsonDocument::Compact);
    // 输出压缩后的 JSON 字符串
    qDebug() << compactJson;
    conn->write(compactJson);
    conn->write("\n");
    conn->flush();

}

