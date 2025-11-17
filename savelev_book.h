#pragma once
#include "pch.h"
#include "Utils.h"

class Book
{
private:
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
    static int maxId;
    int id;
    std::wstring Name;
    std::wstring Author;
    int Pages;
    bool IsRead;

public:
    Book();
    virtual ~Book();

    QVector<int> getColumnWidth(QPainter*);
    virtual void draw(QPainter *painter, int x, int& y, QVector<int>& column_widths, int height);

    virtual QStringList getParameters();

    virtual int GetId() { return id; }
    virtual std::wstring GetName() { return Name; }
    virtual std::wstring GetAuthor() { return Author; }
    virtual int GetPages() { return Pages; }
    virtual bool GetStatus() { return IsRead; }

    virtual void SetName(std::wstring name) {Name = name;}
    virtual void SetAuthor(std::wstring author) {Author = author;}
    virtual void SetPages(int pages) {Pages = pages;}
    virtual void SetStatus(bool status) {IsRead = status;}
    virtual void SetId(int ID) {id = ID;}
};

BOOST_CLASS_EXPORT_KEY(Book)

