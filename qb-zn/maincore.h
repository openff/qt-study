#ifndef MAINCORE_H
#define MAINCORE_H

#include <QMainWindow>

namespace Ui {
class MainCore;
}

class MainCore : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainCore(QWidget *parent = nullptr);
    ~MainCore();

private:
    Ui::MainCore *ui;
};

#endif // MAINCORE_H
