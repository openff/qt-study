#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    accesssMgr =new QNetworkAccessManager(this);

    QObject::connect(accesssMgr,QOverload<QNetworkReply*>::of(&QNetworkAccessManager::finished),this,
                     [this](QNetworkReply* reply){
            QString read=reply->readAll();
            ui->textBrowser->setText(read);
            reply->deleteLater();  //释放
    });

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_clicked()
{
     ui->label->setText("数据正在下载中，请耐心等待......");
     QString url=ui->textEdit->toPlainText();
     qDebug()<<url;
     accesssMgr->get(QNetworkRequest(QUrl(url)));
}
