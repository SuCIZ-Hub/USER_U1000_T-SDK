#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "softdogclass.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    SoftDogClass *softDog;

private slots:
    void check();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
