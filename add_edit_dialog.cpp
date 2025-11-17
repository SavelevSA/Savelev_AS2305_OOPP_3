#include "add_edit_dialog.h"
#include "ui_add_edit_dialog.h"
#include <algorithm>
#include <QMessageBox>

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

    ui->NameEdit->setText(QString::fromStdWString(currentBook->GetName()));
    ui->AuthorEdit->setText(QString::fromStdWString(currentBook->GetAuthor()));
    ui->PagesBox->setValue(currentBook->GetPages());
    ui->StatusBox->setChecked(currentBook->GetStatus());

    auto textbook = std::dynamic_pointer_cast<Textbook>(currentBook);
    if (textbook) {
        ui->comboBox->setCurrentIndex(1);
        ui->SubjectEdit->setText(QString::fromStdWString(textbook->GetSubject()));
        ui->GradeBox->setValue(textbook->GetGradeLevel());
    } else {
        ui->comboBox->setCurrentIndex(0);
    }

    updateFieldsVisibility();
}

void AddEditDialog::onSaveClicked()
{
    if (ui->NameEdit->text().isEmpty() || ui->AuthorEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните название и автора");
        return;
    }

    if (ui->comboBox->currentIndex() == 1) {
        if (ui->SubjectEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Заполните предмет для учебника");
            return;
        }
    }

    if (currentMode == Mode::Edit && currentBook) {
        // Обновляем базовые атрибуты книги через сеттеры
        currentBook->SetName(ui->NameEdit->text().toStdWString());
        currentBook->SetAuthor(ui->AuthorEdit->text().toStdWString());
        currentBook->SetPages(ui->PagesBox->value());
        currentBook->SetStatus(ui->StatusBox->isChecked());

        auto textbook = std::dynamic_pointer_cast<Textbook>(currentBook);
        if (textbook) {
            if (ui->comboBox->currentIndex() == 1) {
                textbook->SetSubject(ui->SubjectEdit->text().toStdWString());
                textbook->SetGradeLevel(ui->GradeBox->value());
            } else {
                auto newBook = std::make_shared<Book>();
                newBook->SetId(currentBook->GetId());
                newBook->SetName(ui->NameEdit->text().toStdWString());
                newBook->SetAuthor(ui->AuthorEdit->text().toStdWString());
                newBook->SetPages(ui->PagesBox->value());
                newBook->SetStatus(ui->StatusBox->isChecked());
                currentBook = newBook;
            }
        } else {
            if (ui->comboBox->currentIndex() == 1) {
                auto newTextbook = std::make_shared<Textbook>();
                newTextbook->SetId(currentBook->GetId());
                newTextbook->SetName(ui->NameEdit->text().toStdWString());
                newTextbook->SetAuthor(ui->AuthorEdit->text().toStdWString());
                newTextbook->SetPages(ui->PagesBox->value());
                newTextbook->SetStatus(ui->StatusBox->isChecked());
                newTextbook->SetSubject(ui->SubjectEdit->text().toStdWString());
                newTextbook->SetGradeLevel(ui->GradeBox->value());
                currentBook = newTextbook;
            }
        }
    }
    else
    {
        std::shared_ptr<Book> newBook;

        if (ui->comboBox->currentIndex() == 0) {
            newBook = std::make_shared<Book>();
        } else {
            newBook = std::make_shared<Textbook>();
            auto textbook = std::dynamic_pointer_cast<Textbook>(newBook);
            textbook->SetSubject(ui->SubjectEdit->text().toStdWString());
            textbook->SetGradeLevel(ui->GradeBox->value());
        }

        newBook->SetName(ui->NameEdit->text().toStdWString());
        newBook->SetAuthor(ui->AuthorEdit->text().toStdWString());
        newBook->SetPages(ui->PagesBox->value());
        newBook->SetStatus(ui->StatusBox->isChecked());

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
