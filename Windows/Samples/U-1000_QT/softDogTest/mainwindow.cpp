#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

#include <QLibrary>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    softDog = new SoftDogClass();
    connect(ui->pushButton,SIGNAL(clicked(bool)),this,SLOT(check()));
}

MainWindow::~MainWindow()
{
    delete ui;
    delete softDog;
}

void MainWindow::check()
{
   bool b = softDog->CheckDog();
   if(b){
       ui->lineEdit->setText("Pass");
   }
   else{
       ui->lineEdit->setText("Failed");
   }
}
