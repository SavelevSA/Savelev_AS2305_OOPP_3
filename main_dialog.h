#ifndef MAIN_DIALOG_H
#define MAIN_DIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "Savelev_Book.h"
#include "Savelev_Textbook.h"

class Book;
class Textbook;

namespace Ui {
class MainDialog;
}

class MainDialog : public QDialog
{
    Q_OBJECT

public:
    Ui::MainDialog *ui;
    explicit MainDialog(QWidget *parent = nullptr);
    ~MainDialog();

    void setBooks(const std::vector<std::shared_ptr<Book>>& books);
    std::vector<std::shared_ptr<Book>> getBooks() const;

private slots:
    void onBookSelectionChanged();
    void onAddBookClicked();
    void onEditBookClicked();
    void onRemoveBookClicked();
    void onCloseClicked();

private:
    void updateBookList();
    void clearFields();
    void updateFieldsVisibility(bool isTextbook);

    std::vector<std::shared_ptr<Book>> books;
    int currentIndex;
};

#endif // MAIN_DIALOG_H
