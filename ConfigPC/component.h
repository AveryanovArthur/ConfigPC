#ifndef COMPONENT_H
#define COMPONENT_H

#include <QString>

struct Component
{
    long long id = 0;
    QString category;
    QString name;
    int price = 0;
    int powerDraw = 0;
    int powerCapacity = 0;
    QString socket;

    bool isValid() const
    {
        return id > 0 && !category.isEmpty() && !name.isEmpty() && price >= 0 && powerDraw >= 0 && powerCapacity >= 0;
    }

    bool isPsu() const
    {
        return category.compare("PSU", Qt::CaseInsensitive) == 0;
    }
};

#endif // COMPONENT_H
