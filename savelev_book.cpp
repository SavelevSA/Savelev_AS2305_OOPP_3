#include "pch.h"
#include "Savelev_Book.h"
#include "add_edit_dialog.h"
#include "ui_add_edit_dialog.h"

using namespace std;

int Book::maxId = -1;

Book::Book()
{
    maxId++;
    id = maxId;
    Name = L"None";
    Author = L"None";
    Pages = 0;
    IsRead = 0;
}

Book::~Book()
{
}

QVector<int> Book::getColumnWidth(QPainter* painter)
{
    QStringList data = getParameters();
    QVector<int> widths(data.size(), 0);

    for (int i = 0; i < data.size(); i++)
        widths[i] = painter->fontMetrics().horizontalAdvance(data[i]);

    return widths;
}

void Book::draw(QPainter *painter, int x, int &y, QVector<int>& column_widths, int height)
{
    QStringList parameters = getParameters();
    int indentation = 0;
    for (int i = 0; i < column_widths.size(); i++){
        QRect headerRect(x + indentation, y, column_widths[i] + 20, height);
        indentation += column_widths[i] + 20;
        painter->drawRect(headerRect);
        if (i < parameters.size()){
            painter->drawText(headerRect, Qt::AlignCenter, parameters[i]);
        }
        else{
            painter->drawText(headerRect, Qt::AlignCenter, "-");
        }

    }
    y += height;
}

QStringList Book::getParameters()
{
    QString Status = IsRead ? "Прочитано" : "Непрочитано";
    return QStringList({QString::number(id),
                        QString::fromStdWString(Name),
                        QString::fromStdWString(Author),
                        QString::number(Pages),
                        Status});
}

void Book::Setter(wstring name, wstring author, int pages, bool status)
{
    Name = name;
    Author = author;
    Pages = pages;
    IsRead = status;
}

void Book::updateFromDialog(AddEditDialog* dialog)
{
    auto ui = dialog->ui;
    Setter(
        ui->NameEdit->text().toStdWString(),
        ui->AuthorEdit->text().toStdWString(),
        ui->PagesBox->value(),
        ui->StatusBox->isChecked()
        );
}

bool Book::validateDialogData(AddEditDialog* dialog)
{
    auto ui = dialog->ui;
    if (ui->NameEdit->text().isEmpty() || ui->AuthorEdit->text().isEmpty()) {
        return false;
    }
    return true;
}

BOOST_CLASS_EXPORT_IMPLEMENT(Book)
