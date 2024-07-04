#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

#include<QFile>

#include<QJsonDocument>
#include<QJsonParseError>
#include<QJsonObject>

#include<QMessageBox>
#include<QDebug>

QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private slots:
    void on_writeJson_clicked();

    void on_readJson_clicked();

private:
    Ui::Dialog *ui;
};
#endif // DIALOG_H
