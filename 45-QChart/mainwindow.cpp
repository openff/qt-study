#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //创建曲线对象
    QSplineSeries* s1=new QSplineSeries;
    //赋值
    s1->append(0,5);
    s1->append(1,3);
    s1->append(2,5);
    s1->append(3,9);
    s1->append(4,6);
    s1->append(5,16);
    s1->append(6,10);
    s1->append(7,12);
    s1->append(8,17);
    s1->append(9,19);

    //图表对象
    QChart* chart=ui->chartview->chart();
    chart->legend()->hide(); //隐藏图表比例
    chart->addSeries(s1);
    chart->setTitle("图标-标题");
    chart->createDefaultAxes();//创建默认坐标轴
    //设置y轴范围
    chart->axes(Qt::Vertical).first()->setRange(0,20);
}

MainWindow::~MainWindow()
{
    delete ui;
}

