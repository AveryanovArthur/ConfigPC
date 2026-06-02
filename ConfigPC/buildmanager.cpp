#include "buildmanager.h"

void BuildManager::setComponent(const QString &category, const Component &component)
{
    m_selected.insert(category, component);
}

void BuildManager::clearBuild()
{
    m_selected.clear();
}

void BuildManager::removeCategory(const QString &category)
{
    m_selected.remove(category);
}

bool BuildManager::hasComponent(const QString &category) const
{
    return m_selected.contains(category);
}

Component BuildManager::component(const QString &category) const
{
    return m_selected.value(category);
}

int BuildManager::totalPrice() const
{
    int total = 0;
    for (const Component &component : m_selected) {
        total += component.price;
    }
    return total;
}

int BuildManager::totalPowerDraw() const
{
    int total = 0;
    for (const Component &component : m_selected) {
        if (!component.isPsu()) {
            total += component.powerDraw;
        }
    }
    return total;
}

int BuildManager::selectedCount() const
{
    return m_selected.size();
}

QStringList BuildManager::categories() const
{
    return m_selected.keys();
}

const QHash<QString, Component> &BuildManager::selectedComponents() const
{
    return m_selected;
}
