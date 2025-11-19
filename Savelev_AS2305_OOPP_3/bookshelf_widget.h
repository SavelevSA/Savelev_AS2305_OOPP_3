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

signals:

};

#endif // BOOKSHELF_WIDGET_H
