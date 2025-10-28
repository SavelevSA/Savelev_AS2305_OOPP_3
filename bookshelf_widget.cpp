#include "bookshelf_widget.h"

Bookshelf_Widget::Bookshelf_Widget(QWidget *parent)
    : QWidget{parent}
{

}

void Bookshelf_Widget::paintEvent(QPaintEvent *event)
{
    if(bs.isEmpty()){
        return;
    }

    QPainter painter(this);

    QFont font("Arial", 14);
    QFontMetrics fontMetrics(font);
    painter.setFont(font);

    int startX = 20;
    int startY = 20;
    int height = 30;

    QStringList headers = { "ID", "Название", "Автор", "Страницы", "Статус", "Предмет", "Курс" };
    QVector<int> columnsWidth = getColumnsWidth(&painter, headers);
    int indentation = 0;
    for (int col = 0; col < columnsWidth.size(); col++){
        QRect headerRect(startX + indentation, startY, columnsWidth[col] + 20, height);
        indentation += columnsWidth[col] + 20;
        painter.drawRect(headerRect);
        painter.drawText(headerRect, Qt::AlignCenter, headers[col]);
    }
    startY += height;
    bs.draw(&painter, startX, startY, columnsWidth, height);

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
