#ifndef JSONSTORAGEADAPTER_H
#define JSONSTORAGEADAPTER_H

#include "buildmanager.h"
#include "componentrepository.h"

#include <QString>

class JsonStorageAdapter
{
public:
    bool saveCurrentBuild(const QString &path, const BuildManager &build, QString &errorMessage) const;
    bool loadCurrentBuild(const QString &path, const ComponentRepository &repository, BuildManager &build, QString &errorMessage) const;
};

#endif // JSONSTORAGEADAPTER_H
