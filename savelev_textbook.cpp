#include "add_edit_dialog.h"
#include "pch.h"
#include "ui_add_edit_dialog.h"
#include "Savelev_Textbook.h"

using namespace std;

Textbook::Textbook() : Book()
{
    Subject = L"None";
    GradeLevel = 0;
}

Textbook::~Textbook()
{
}

QStringList Textbook::getParameters()
{
    QString Status = IsRead ? "Прочитано" : "Непрочитано";
    return QStringList({QString::number(id),
        QString::fromStdWString(Name),
        QString::fromStdWString(Author),
        QString::number(Pages),
        Status,
        QString::fromStdWString(Subject),
        QString::number(GradeLevel),});
}

void Textbook::updateFromDialog(AddEditDialog* dialog)
{
    auto ui = dialog->ui;
    Name = ui->NameEdit->text().toStdWString();
    Author = ui->AuthorEdit->text().toStdWString();
    Pages = ui->PagesBox->value();
    IsRead = ui->StatusBox->isChecked();
    Subject = ui->SubjectEdit->text().toStdWString();
    GradeLevel = ui->GradeBox->value();
}

bool Textbook::validateDialogData(AddEditDialog* dialog)
{
    auto ui = dialog->ui;
    if (!Book::validateDialogData(dialog)) {
        return false;
    }
    return !(ui->comboBox->currentIndex() == 1 && ui->SubjectEdit->text().isEmpty());
}

void Textbook::Setter(wstring name, wstring author, int pages, bool status,
                      wstring subject, int grade)
{
    Book::Setter(name, author, pages, status);
    Subject = subject;
    GradeLevel = grade;
}

void Textbook::Setter(wstring subject, int grade)
{
    Subject = subject;
    GradeLevel = grade;
}

BOOST_CLASS_EXPORT_IMPLEMENT(Textbook)
