#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QDebug>

//下拉式选择框控件
#include<QComboBox>
#include<QGridLayout>
#include<QMessageBox>

//下拉式字体选择控件
#include<QFontComboBox>
#include<QLabel>
#include<QDebug>

//输入框控件
#include<QLineEdit>
#include<QPushButton>
//处理文本行
#include<QTextEdit>
#include<QTextLayout>
//QPlainTextEdit 是 Qt 中用于显示和编辑纯文本的控件。它是 QTextEdit 的一个简化版本,专注于提供基本的文本编辑功能,而不包含 QTextEdit 中的更复杂的富文本编辑特性。
#include<QPlainTextEdit>
#include<QRadioButton>
#include<QDir>

//实现数值输入的控件  数值范围
#include<QSpinBox>

//时间控件  输入和显示时间的控件  输入和选择日期的控件。 同时用于输入和选择日期和时间的控件。
/*
如果只需要输入和选择时间,使用 QTimeEdit 即可。
如果只需要输入和选择日期,使用 QDateEdit。
如果需要同时输入和选择日期和时间,使用 QDateTimeEdit。
*/
#include<QTimeEdit>
#include<QDateEdit>
#include<QDateTimeEdit>

//控制滚动条的控件
#include<QScrollBar>

//键盘快捷键
#include<QKeySequenceEdit>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void setComboxWidget();
    void setFontComboxWidget();
    void setLineEdit();
    void setTextEdit();
    void setSpinbox();
    void setDoubleSpinbox();
    void setQTimeEdit();
    void setQScrolbar();
    void setQkeyqueueEdit();
public slots:
    void setSpinboxSLOT(int data);
private:
    Ui::MainWindow *ui;
    QGridLayout* grid;
};
#endif // MAINWINDOW_H
