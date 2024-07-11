#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QtCharts>
#include <QBarSet> //用来表示一个系列(如系列A)内部的某组数据。一个QBarSeries可以包含多个QBarSet。
using namespace QtCharts;
#include <QBarSeries>//用来绘制基本的条形图,每个QBarSet对应图表上的一个条。

#include <QBarCategoryAxis>//用于绘制分类轴,一般用于条形图的x轴。

#include <QValueAxis>//用于绘制数值轴,一般用于条形图的y轴。

#include <QStackedBarSeries>//用来绘制堆积条形图,不同QBarSet间数据会叠加堆加。

#include <QChartView>//用于在界面上展示和渲染图表。
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
