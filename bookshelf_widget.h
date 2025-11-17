#ifndef BOOKSHELF_WIDGET_H
#define BOOKSHELF_WIDGET_H

#include "pch.h"
#include "Savelev_Bookshelf.h"
#include <functional>

class Bookshelf_Widget : public QWidget
{
    Q_OBJECT
public:
    Bookshelf bs;
    explicit Bookshelf_Widget(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    void load(const QString& path);
    void save(const QString& path);
    void clear();
    QVector<int> getColumnsWidth(QPainter* painter, const QStringList& headers);

    void addBook(std::shared_ptr<Book> book);
    void removeBook(int index);
    void updateBook(int index, std::shared_ptr<Book> book);
    std::vector<std::shared_ptr<Book>> getBooks();

signals:
    void booksChanged(); // Сигнал об изменении списка книг

};

#endif // BOOKSHELF_WIDGET_H
