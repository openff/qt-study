#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QMainWindow>
#include<QPushButton>
//工具按钮
#include<QToolBar>
#include<QToolButton>

//单选框
#include<QRadioButton>
#include<QVector>
#include<QTime>
#include<QColor>

//多选框
#include<QCheckBox>


//超链接
#include<QCommandLinkButton>


//按钮盒
#include<QDialogButtonBox>
#include <QLabel>
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:


    QPushButton* pb1,*pb2;
    void setQPushButton();

private slots:
    void qpbColor();
    void qpb2Color();

private:
    QToolBar *tbar;
    QToolButton* tbt;
    void setQToolButton();

private:
    QRadioButton* rdb1,*rdb2;
    void setQRadioButton();
    QVector<QColor> m_color;
    QTimer * m_switchQtimes;
    int m_colorCurrent_index;
private slots:
        void setColorDynamic();
        void setColorStatic();
        void handleRadioButtonToggled(bool checked);

private:
    QCheckBox* qcb;
    void setQcheckBox();
private slots:
    void setQcheckBoxSlots(int);

private:
    QCommandLinkButton* clb;
    void setQCommandLinkButton();
private slots:
    void setQCommandLinkButtonLots();


private:
    QDialogButtonBox *dbb;
    QPushButton*pb;
    QLabel* outputLabel;
    void setQDialogButtonBox();
private slots:
    void setQDialogButtonBoxLots(QAbstractButton*);

};
#endif // MAINWINDOW_H
