#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

#include<QLabel>
#include<QPushButton>
#include<QTextEdit>
#include<QHBoxLayout>
#include<QGridLayout>
#include<QString>


#include<QFileDialog>

//颜色对话框
#include<QColorDialog>
#include<QFrame>


//字体选择对话框
#include<QFontDialog>

//输入对话框
#include<QInputDialog>

//消息对话框
#include<QMessageBox>


QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

    void setFileDialog();
    void setColorDialog();
    void setFontDialog();
    void setInputDialog();
    void setMessageBox();

    void setMYselftMessageBox();
signals:
    void qpbSignal(QPushButton*);
public slots:
    void setMessageBoxSLOT();

private:
    Ui::Dialog *ui;
    QGridLayout* grid;
};
#endif // DIALOG_H
