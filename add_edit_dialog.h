#ifndef ADD_EDIT_DIALOG_H
#define ADD_EDIT_DIALOG_H

#include <QDialog>
#include <memory>

// Forward declarations
class Book;
class Textbook;

namespace Ui {
class AddEditDialog;
}

class AddEditDialog : public QDialog
{
    Q_OBJECT

public:
    Ui::AddEditDialog *ui;
    enum class Mode { Add, Edit };

    explicit AddEditDialog(QWidget *parent = nullptr,
                           Mode mode = Mode::Add,
                           std::shared_ptr<Book> book = nullptr);
    ~AddEditDialog();

    std::shared_ptr<Book> getBook() const;

    // Добавьте метод для получения ui
    Ui::AddEditDialog* getUi() const { return ui; }

private slots:
    void onBookTypeChanged(int index);
    void onSaveClicked();
    void onCancelClicked();

private:
    void setupConnections();
    void fillFieldsFromBook();
    void updateFieldsVisibility();

    Mode currentMode;
    std::shared_ptr<Book> currentBook;

    friend class Book;
    friend class Textbook;
};

#endif // ADD_EDIT_DIALOG_H
