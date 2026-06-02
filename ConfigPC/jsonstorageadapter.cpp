#include "jsonstorageadapter.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

bool JsonStorageAdapter::saveCurrentBuild(const QString &path, const BuildManager &build, QString &errorMessage) const
{
    QJsonObject root;
    root.insert("buildId", 1);
    root.insert("totalPrice", build.totalPrice());

    QJsonArray componentIds;
    for (const Component &component : build.selectedComponents()) {
        componentIds.append(component.id);
    }
    root.insert("components", componentIds);

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        errorMessage = QString("Cannot save current build: %1").arg(path);
        return false;
    }

    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    return true;
}

bool JsonStorageAdapter::loadCurrentBuild(const QString &path,
                                          const ComponentRepository &repository,
                                          BuildManager &build,
                                          QString &errorMessage) const
{
    QFile file(path);
    if (!file.exists()) {
        // Create an empty file according to task requirements.
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            file.write("{\n  \"buildId\": 1,\n  \"components\": [],\n  \"totalPrice\": 0\n}\n");
            file.close();
        }
        return true;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMessage = QString("Cannot read current build: %1").arg(path);
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        errorMessage = QString("Current build parse error: %1").arg(parseError.errorString());
        return false;
    }

    build.clearBuild();
    const QJsonArray componentIds = doc.object().value("components").toArray();
    for (const QJsonValue &idValue : componentIds) {
        const long long id = idValue.toInteger(0);
        if (!repository.contains(id)) {
            continue;
        }
        const Component component = repository.componentById(id);
        build.setComponent(component.category, component);
    }

    return true;
}
