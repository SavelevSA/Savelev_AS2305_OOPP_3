// add_edit_dialog.cpp
#include "add_edit_dialog.h"
#include "ui_add_edit_dialog.h"
#include <algorithm>
#include <QMessageBox>
#include "Savelev_Textbook.h"

AddEditDialog::AddEditDialog(QWidget *parent, Mode mode, std::shared_ptr<Book> book)
    : QDialog(parent),
    ui(new Ui::AddEditDialog),
    currentMode(mode),
    currentBook(book)
{
    ui->setupUi(this);

    setWindowTitle(currentMode == Mode::Add ? "Добавить книгу" : "Редактировать книгу");

    setupConnections();

    ui->PagesBox->setRange(1, 5000);
    ui->GradeBox->setRange(1, 6);

    if (mode == Mode::Edit && book) {
        fillFieldsFromBook();
    } else {
        updateFieldsVisibility();
    }
}

AddEditDialog::~AddEditDialog()
{
    delete ui;
}

void AddEditDialog::setupConnections()
{
    connect(ui->comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AddEditDialog::onBookTypeChanged);
    connect(ui->DeleteButton, &QPushButton::clicked, this, &AddEditDialog::onSaveClicked);
    connect(ui->CloseButton, &QPushButton::clicked, this, &AddEditDialog::onCancelClicked);

    updateFieldsVisibility();
}

void AddEditDialog::onBookTypeChanged(int index)
{
    updateFieldsVisibility();
}

void AddEditDialog::updateFieldsVisibility()
{
    bool isTextbook = (ui->comboBox->currentIndex() == 1);

    if (isTextbook) {
        ui->tabWidget->setTabEnabled(1, true);
        ui->tabWidget->setCurrentIndex(0);
    } else {
        ui->tabWidget->setTabEnabled(1, false);
        ui->tabWidget->setCurrentIndex(0);
    }
}

void AddEditDialog::fillFieldsFromBook()
{
    if (!currentBook) return;

    currentBook->fillDialogFields(this);
    updateFieldsVisibility();
}

void AddEditDialog::onSaveClicked()
{
    if (currentMode == Mode::Edit && currentBook) {
        if (!currentBook->validateDialogData(this)) {
            QMessageBox::warning(this, "Ошибка", "Заполните обязательные поля");
            return;
        }

        bool shouldBeTextbook = (ui->comboBox->currentIndex() == 1);
        bool isCurrentlyTextbook = dynamic_cast<Textbook*>(currentBook.get()) != nullptr;

        if (shouldBeTextbook != isCurrentlyTextbook) {
            std::shared_ptr<Book> newBook;

            if (shouldBeTextbook) {
                newBook = std::make_shared<Textbook>();
            } else {
                newBook = std::make_shared<Book>();
            }

            newBook->SetId(currentBook->GetId());
            newBook->updateFromDialog(this);
            currentBook = newBook;
            Book::maxId--;
        } else {
            currentBook->updateFromDialog(this);
        }
    }
    else
    {
        std::shared_ptr<Book> newBook;

        if (ui->comboBox->currentIndex() == 0) {
            newBook = std::make_shared<Book>();
        } else {
            newBook = std::make_shared<Textbook>();
        }

        if (!newBook->validateDialogData(this)) {
            QMessageBox::warning(this, "Ошибка", "Заполните обязательные поля");
            return;
        }

        newBook->updateFromDialog(this);
        currentBook = newBook;
    }

    accept();
}

void AddEditDialog::onCancelClicked()
{
    reject();
}

std::shared_ptr<Book> AddEditDialog::getBook() const
{
    return currentBook;
}
