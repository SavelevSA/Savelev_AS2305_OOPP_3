#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "main_dialog.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
    QString filename;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionOpen_2_clicked();

    void on_actionSave_2_clicked();

    void on_actionEdit_2_clicked();

    void on_actionClear_2_clicked();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
