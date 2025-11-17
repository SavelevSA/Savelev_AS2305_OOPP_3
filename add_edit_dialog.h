#ifndef ADD_EDIT_DIALOG_H
#define ADD_EDIT_DIALOG_H

#include <QDialog>
#include <QComboBox>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "Savelev_Book.h"
#include "Savelev_Textbook.h"

namespace Ui {
class AddEditDialog;
}

class AddEditDialog : public QDialog
{
    Q_OBJECT

public:
    enum class Mode { Add, Edit };

    explicit AddEditDialog(QWidget *parent = nullptr,
                           Mode mode = Mode::Add,
                           std::shared_ptr<Book> book = nullptr);
    ~AddEditDialog();

    std::shared_ptr<Book> getBook() const;

private slots:
    void onBookTypeChanged(int index);
    void onSaveClicked();
    void onCancelClicked();

private:
    void setupConnections();
    void fillFieldsFromBook();
    void updateFieldsVisibility();

    Ui::AddEditDialog *ui;
    Mode currentMode;
    std::shared_ptr<Book> currentBook;
};

#endif // ADD_EDIT_DIALOG_H
