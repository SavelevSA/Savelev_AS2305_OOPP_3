#include "main_dialog.h"
#include "ui_main_dialog.h"
#include "add_edit_dialog.h"
#include <algorithm>

MainDialog::MainDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MainDialog),
    currentIndex(-1)
{
    ui->setupUi(this);
    setWindowTitle("Редактор книг");

    connect(ui->Items, &QListWidget::currentRowChanged, this, &MainDialog::onBookSelectionChanged);
    connect(ui->AddButton, &QPushButton::clicked, this, &MainDialog::onAddBookClicked);
    connect(ui->EditButton, &QPushButton::clicked, this, &MainDialog::onEditBookClicked);
    connect(ui->DeleteButton, &QPushButton::clicked, this, &MainDialog::onRemoveBookClicked);
    connect(ui->CloseButton, &QPushButton::clicked, this, &MainDialog::onCloseClicked);

    ui->NameEdit->setReadOnly(true);
    ui->AuthorEdit->setReadOnly(true);
    ui->PagesBox->setReadOnly(true);
    ui->PagesBox->setRange(0, 5000);
    ui->StatusBox->setEnabled(false);
    ui->SubjectEdit->setReadOnly(true);
    ui->GradeBox->setReadOnly(true);
    ui->GradeBox->setRange(0, 6);

    clearFields();
}

MainDialog::~MainDialog()
{
    delete ui;
}

void MainDialog::setBooks(const std::vector<std::shared_ptr<Book>>& newBooks)
{
    books = newBooks;
    updateBookList();
    clearFields();
}

std::vector<std::shared_ptr<Book>> MainDialog::getBooks() const
{
    return books;
}

void MainDialog::updateBookList()
{
    int selectedRow = ui->Items->currentRow();

    ui->Items->clear();

    std::for_each(books.begin(), books.end(), [this](const std::shared_ptr<Book>& book) {
        QString bookName = QString::fromStdWString(book->GetName());
        if (auto textbook = std::dynamic_pointer_cast<Textbook>(book)) {
            bookName += " (Учебник)";
        }
        ui->Items->addItem(bookName);
    });

    if (selectedRow >= 0 && selectedRow < ui->Items->count()) {
        ui->Items->setCurrentRow(selectedRow);
    } else if (ui->Items->count() > 0) {
        ui->Items->setCurrentRow(ui->Items->count() - 1);
    }
}

void MainDialog::clearFields()
{
    ui->NameEdit->clear();
    ui->AuthorEdit->clear();
    ui->PagesBox->setValue(0);
    ui->StatusBox->setChecked(false);
    ui->SubjectEdit->clear();
    ui->GradeBox->setValue(0);

    updateFieldsVisibility(false);
}

void MainDialog::updateFieldsVisibility(bool isTextbook)
{
    ui->SubjectLabel->setVisible(isTextbook);
    ui->SubjectEdit->setVisible(isTextbook);
    ui->GradeLabel->setVisible(isTextbook);
    ui->GradeBox->setVisible(isTextbook);
}

void MainDialog::onBookSelectionChanged()
{
    int row = ui->Items->currentRow();
    currentIndex = row;

    if (row >= 0 && row < books.size()) {
        auto book = books[row];

        ui->NameEdit->setText(QString::fromStdWString(book->GetName()));
        ui->AuthorEdit->setText(QString::fromStdWString(book->GetAuthor()));
        ui->PagesBox->setValue(book->GetPages());
        ui->StatusBox->setChecked(book->GetStatus());

        auto textbook = std::dynamic_pointer_cast<Textbook>(book);
        if (textbook) {
            ui->SubjectEdit->setText(QString::fromStdWString(textbook->GetSubject()));
            ui->GradeBox->setValue(textbook->GetGradeLevel());
            updateFieldsVisibility(true);
        } else {
            updateFieldsVisibility(false);
        }
    } else {
        clearFields();
    }
}

void MainDialog::onAddBookClicked()
{
    AddEditDialog dialog(this, AddEditDialog::Mode::Add);
    if (dialog.exec() == QDialog::Accepted) {
        auto newBook = dialog.getBook();
        books.push_back(newBook);
        updateBookList();
        ui->Items->setCurrentRow(ui->Items->count() - 1);
    }
}

void MainDialog::onEditBookClicked()
{
    if (currentIndex < 0 || currentIndex >= books.size()) {
        return;
    }

    int originalIndex = currentIndex;

    AddEditDialog dialog(this, AddEditDialog::Mode::Edit, books[currentIndex]);
    if (dialog.exec() == QDialog::Accepted) {
        auto updatedBook = dialog.getBook();

        int originalId = books[originalIndex]->GetId();
        updatedBook->SetId(originalId);

        books[originalIndex] = updatedBook;
        updateBookList();
        ui->Items->setCurrentRow(originalIndex);
        onBookSelectionChanged();
    }
}

void MainDialog::onRemoveBookClicked()
{
    if (currentIndex < 0 || currentIndex >= books.size()) {
        return;
    }

    int indexToRemove = currentIndex;

    books.erase(books.begin() + indexToRemove);
    updateBookList();

    if (!books.empty()) {
        int newIndex = std::min(indexToRemove, static_cast<int>(books.size()) - 1);
        ui->Items->setCurrentRow(newIndex);
        currentIndex = newIndex;
        onBookSelectionChanged();
    } else {
        clearFields();
        currentIndex = -1;
    }
}

void MainDialog::onCloseClicked()
{
    accept();
}
