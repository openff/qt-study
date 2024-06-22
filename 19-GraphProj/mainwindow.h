#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include"drawwidget.h"

#include <QMainWindow>
#include<QLabel>
#include<QComboBox>
#include<QSpinBox>
#include<QToolBar>
#include<QColorDialog>
#include<QToolButton>
#include<QGridLayout>




class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void setToolbar();
private:
    QGridLayout* grid;
    QLabel* stylek,*widthk;
    QComboBox* stylev;
    QSpinBox* widthv;
    QPixmap *colorv;
    QToolButton* color,*clear;

    drawWidget* draw;

};
#endif // MAINWINDOW_H
