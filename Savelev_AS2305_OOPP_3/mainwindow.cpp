#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    filename = "";
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionOpen_triggered()
{
    filename = QFileDialog::getOpenFileName(this, tr("Открыть"), QDir::currentPath(), tr("Файл (*.txt)"));
    if (!filename.isEmpty())
        ui->bs_widget->load(filename);
}


void MainWindow::on_actionClear_triggered()
{
    ui->bs_widget->clear();
}


void MainWindow::on_actionSave_triggered()
{
    QString path = QDir::currentPath() + "/Saves";
    QString fileName = QFileDialog::getSaveFileName(this, tr("Сохранить как"), path, tr("Файл (*.txt)"));
    ui->bs_widget->save(fileName);
}

