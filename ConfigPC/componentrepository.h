#ifndef COMPONENTREPOSITORY_H
#define COMPONENTREPOSITORY_H

#include "component.h"

#include <QHash>
#include <QList>
#include <QString>

class ComponentRepository
{
public:
    bool loadCatalog(const QString &catalogPath, QString &errorMessage);
    QList<Component> componentsByCategory(const QString &category) const;
    Component componentById(long long id) const;
    bool contains(long long id) const;

private:
    QList<Component> m_components;
    QHash<long long, Component> m_byId;
};

#endif // COMPONENTREPOSITORY_H
