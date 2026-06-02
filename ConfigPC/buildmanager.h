#ifndef BUILDMANAGER_H
#define BUILDMANAGER_H

#include "component.h"

#include <QHash>
#include <QString>
#include <QStringList>

class BuildManager
{
public:
    void setComponent(const QString &category, const Component &component);
    void clearBuild();
    void removeCategory(const QString &category);
    bool hasComponent(const QString &category) const;
    Component component(const QString &category) const;
    int totalPrice() const;
    int totalPowerDraw() const;
    int selectedCount() const;
    QStringList categories() const;
    const QHash<QString, Component> &selectedComponents() const;

private:
    QHash<QString, Component> m_selected;
};

#endif // BUILDMANAGER_H
