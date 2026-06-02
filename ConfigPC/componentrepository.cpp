#include "componentrepository.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

bool ComponentRepository::loadCatalog(const QString &catalogPath, QString &errorMessage)
{
    QFile file(catalogPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMessage = QString("Cannot open catalog file: %1").arg(catalogPath);
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isArray()) {
        errorMessage = QString("Catalog JSON parse error: %1").arg(parseError.errorString());
        return false;
    }

    QList<Component> parsed;
    QHash<long long, Component> parsedById;
    const QJsonArray arr = doc.array();
    for (const QJsonValue &value : arr) {
        if (!value.isObject()) {
            continue;
        }

        const QJsonObject obj = value.toObject();
        Component component;
        component.id = obj.value("id").toInteger(0);
        component.category = obj.value("category").toString().trimmed();
        component.name = obj.value("name").toString().trimmed();
        component.price = obj.value("price").toInt(-1);
        component.powerDraw = obj.value("powerDraw").toInt(0);
        component.powerCapacity = obj.value("powerCapacity").toInt(0);
        component.socket = obj.value("socket").toString().trimmed();

        if (!component.isValid()) {
            continue;
        }

        parsed.append(component);
        parsedById.insert(component.id, component);
    }

    if (parsed.isEmpty()) {
        errorMessage = "Catalog is empty or invalid.";
        return false;
    }

    m_components = parsed;
    m_byId = parsedById;
    return true;
}

QList<Component> ComponentRepository::componentsByCategory(const QString &category) const
{
    QList<Component> result;
    for (const Component &component : m_components) {
        if (component.category.compare(category, Qt::CaseInsensitive) == 0) {
            result.append(component);
        }
    }
    return result;
}

Component ComponentRepository::componentById(long long id) const
{
    return m_byId.value(id);
}

bool ComponentRepository::contains(long long id) const
{
    return m_byId.contains(id);
}
