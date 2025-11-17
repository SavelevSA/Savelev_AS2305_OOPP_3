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

void MainWindow::on_actionOpen_2_clicked()
{
    filename = QFileDialog::getOpenFileName(this, tr("Открыть"), QDir::currentPath(), tr("Файл (*.txt)"));
    if (!filename.isEmpty())
        ui->bs_widget->load(filename);
}


void MainWindow::on_actionSave_2_clicked()
{
    QString path = QDir::currentPath() + "/Saves";
    QString fileName = QFileDialog::getSaveFileName(this, tr("Сохранить как"), path, tr("Файл (*.txt)"));
    ui->bs_widget->save(fileName);
}


void MainWindow::on_actionEdit_2_clicked()
{
    MainDialog dialog(this);
    dialog.setBooks(ui->bs_widget->getBooks());

    if (dialog.exec() == QDialog::Accepted) {
        auto newBooks = dialog.getBooks();
        ui->bs_widget->clear();
        std::for_each(newBooks.begin(), newBooks.end(), [this](const std::shared_ptr<Book>& book) {
            ui->bs_widget->addBook(book);
        });
        ui->bs_widget->update();
    }
}


void MainWindow::on_actionClear_2_clicked()
{
    ui->bs_widget->clear();
}

