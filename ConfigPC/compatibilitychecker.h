#ifndef COMPATIBILITYCHECKER_H
#define COMPATIBILITYCHECKER_H

#include "buildmanager.h"

#include <QStringList>

class CompatibilityChecker
{
public:
    QStringList validate(const BuildManager &build) const;
};

#endif // COMPATIBILITYCHECKER_H
