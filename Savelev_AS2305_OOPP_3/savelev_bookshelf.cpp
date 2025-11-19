#include "pch.h"
#include "Savelev_Bookshelf.h"
#include "Savelev_Textbook.h"

using namespace std;

Bookshelf::Bookshelf(const string& name) : Name(name) {}

Bookshelf::~Bookshelf() {
    clearBooks();
}

void Bookshelf::clearBooks() {
    Books.clear();
}

void Bookshelf::saveBooks(string name) {
    std::ofstream fout(name, std::ios::binary);
    boost::archive::binary_oarchive ar(fout);
    ar << Books;

}

void Bookshelf::loadBooks(string name) {
    clearBooks();
    std::ifstream fin(name, std::ios::binary);
    boost::archive::binary_iarchive ar(fin);
    ar >> Books;
}

void Bookshelf::draw(QPainter *painter, int x, int &y, QVector<int>& column_widths, int height)
{
    std::for_each(Books.begin(), Books.end(),
                  bind(&Book::draw,std::placeholders::_1, painter, x, std::ref(y), column_widths, height));
}


std::vector<std::shared_ptr<Book> > Bookshelf::getProducts()
{
    return Books;
}

bool Bookshelf::isEmpty() const
{
    return Books.empty();
}
