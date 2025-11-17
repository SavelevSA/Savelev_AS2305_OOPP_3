#include "bookshelf_widget.h"

Bookshelf_Widget::Bookshelf_Widget(QWidget *parent)
    : QWidget{parent}
{

}

void Bookshelf_Widget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    QFont font("Arial", 12, QFont::Bold);
    QFontMetrics fontMetrics(font);
    painter.setFont(font);

    int startX = 20;
    int startY = 20;
    int height = 35;

    QStringList headers = { "ID", "Название", "Автор", "Страницы", "Статус", "Предмет", "Курс" };
    QVector<int> columnsWidth = getColumnsWidth(&painter, headers);

    QBrush headerBrush(QColor(240, 240, 240));
    painter.setBrush(headerBrush);
    painter.setPen(QPen(Qt::black, 1));

    int indentation = 0;
    for (int col = 0; col < columnsWidth.size(); col++){
        QRect headerRect(startX + indentation, startY, columnsWidth[col] + 20, height);
        indentation += columnsWidth[col] + 20;
        painter.drawRect(headerRect);
        painter.drawText(headerRect, Qt::AlignCenter, headers[col]);
    }

    painter.setBrush(Qt::NoBrush);

    startY += height;
    bs.draw(&painter, startX, startY, columnsWidth, height - 5);
}

void Bookshelf_Widget::load(const QString& path)
{
    bs.loadBooks(path.toStdString());
}

void Bookshelf_Widget::save(const QString& path)
{
    bs.saveBooks(path.toStdString());
}

void Bookshelf_Widget::clear()
{
    bs.clearBooks();
    update();
}

QVector<int> Bookshelf_Widget::getColumnsWidth(QPainter* painter, const QStringList& headers)
{
    std::vector<std::shared_ptr<Book>> products = bs.getProducts();
    QVector<int> widths(headers.size(), 0);
    for (int i = 0; i < headers.size(); ++i)
        widths[i] = painter->fontMetrics().horizontalAdvance(headers[i]);

    for (auto product : products){
        QVector<int> w = product->getColumnWidth(painter);
        for (int i = 0; i < w.size(); i++)
            widths[i] = std::max(widths[i], w[i]);
    }

    return widths;
}

void Bookshelf_Widget::addBook(std::shared_ptr<Book> book)
{
    bs.getProducts().push_back(book);
    update();
    emit booksChanged();
}

void Bookshelf_Widget::removeBook(int index)
{
    auto& books = bs.getProducts();
    if (index >= 0 && index < books.size()) {
        books.erase(books.begin() + index);
        update();
        emit booksChanged();
    }
}

void Bookshelf_Widget::updateBook(int index, std::shared_ptr<Book> book)
{
    auto& books = bs.getProducts();
    if (index >= 0 && index < books.size()) {
        books[index] = book;
        update();
        emit booksChanged();
    }
}

std::vector<std::shared_ptr<Book>> Bookshelf_Widget::getBooks()
{
    return bs.getProducts();
}
