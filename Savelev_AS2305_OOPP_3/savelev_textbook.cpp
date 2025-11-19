#include "pch.h"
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

BOOST_CLASS_EXPORT_IMPLEMENT(Textbook)
