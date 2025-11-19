// savelev_book.h
#pragma once
#include "pch.h"
#include "Utils.h"


class Book
{
private:
    friend class AddEditDialog;
    friend class boost::serialization::access;

    template<class Archive>
    void serialize(Archive& ar, const unsigned int version)
    {
        ar& id;
        ar& Name;
        ar& Author;
        ar& Pages;
        ar& IsRead;
        ar& maxId;
    }

protected:
    int id;
    std::wstring Name;
    std::wstring Author;
    int Pages;
    bool IsRead;

public:
    static int maxId;
    Book();
    virtual ~Book();

    QVector<int> getColumnWidth(QPainter*);
    virtual void draw(QPainter *painter, int x, int& y, QVector<int>& column_widths, int heightz);

    virtual QStringList getParameters();

    // Виртуальные методы для работы с диалогом
    //virtual void fillDialogFields(AddEditDialog* dialog);
    virtual void updateFromDialog(AddEditDialog* dialog);
    virtual bool validateDialogData(AddEditDialog* dialog);

    virtual void Setter(std::wstring name, std::wstring author, int pages, bool status);
    virtual void Setter(std::wstring name, std::wstring author, int pages, bool status,
                        std::wstring subject, int grade) { Setter(name, author, pages, status); }

    virtual int GetId() { return id; }
    virtual std::wstring GetName() { return Name; }
    virtual std::wstring GetAuthor() { return Author; }
    virtual int GetPages() { return Pages; }
    virtual bool GetStatus() { return IsRead; }
    virtual std::wstring GetSubject() { return L""; }
    virtual int GetGradeLevel() { return 0; }

    virtual void SetName(std::wstring name) {Name = name;}
    virtual void SetAuthor(std::wstring author) {Author = author;}
    virtual void SetPages(int pages) {Pages = pages;}
    virtual void SetStatus(bool status) {IsRead = status;}
    virtual void SetId(int ID) {id = ID;}
    virtual void SetSubject(std::wstring subject) {}
    virtual void SetGradeLevel(int level) {}

    template<typename DialogType>
    void fillDialogFields(DialogType* dialog) const
    {
        auto ui = dialog->ui;
        ui->NameEdit->setText(QString::fromStdWString(Name));
        ui->AuthorEdit->setText(QString::fromStdWString(Author));
        ui->PagesBox->setValue(Pages);
        ui->StatusBox->setChecked(IsRead);
        //ui->comboBox->setCurrentIndex(0);
    }

};

BOOST_CLASS_EXPORT_KEY(Book)
