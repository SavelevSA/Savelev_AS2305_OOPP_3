#pragma once
#include "pch.h"
#include "Savelev_Book.h"
#include "Savelev_Textbook.h"

class Bookshelf
{
private:
    std::string Name;
    std::vector<std::shared_ptr<Book>> Books;

public:
    Bookshelf(const std::string& name = "None");
    ~Bookshelf();

    bool isEmpty() const;
    void draw(QPainter *painter, int x, int &y, QVector<int>& column_widths, int height);
    std::vector<std::shared_ptr<Book>>& getProducts();
    void clearBooks();
    void saveBooks(std::string);
    void loadBooks(std::string);
};

