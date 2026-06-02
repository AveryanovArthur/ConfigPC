#include "compatibilitychecker.h"

QStringList CompatibilityChecker::validate(const BuildManager &build) const
{
    QStringList issues;
    if (build.selectedCount() < 2) {
        issues << "Need at least 2 selected components for validation.";
    }

    const Component cpu = build.component("CPU");
    const Component motherboard = build.component("Motherboard");
    if (cpu.id > 0 && motherboard.id > 0) {
        if (cpu.socket.isEmpty() || motherboard.socket.isEmpty()) {
            issues << "CPU or motherboard socket is missing.";
        } else if (cpu.socket.compare(motherboard.socket, Qt::CaseInsensitive) != 0) {
            issues << QString("Socket mismatch: CPU (%1) vs Motherboard (%2).")
                          .arg(cpu.socket, motherboard.socket);
        }
    }

    const Component psu = build.component("PSU");
    if (psu.id > 0) {
        const int draw = build.totalPowerDraw();
        if (psu.powerCapacity <= 0) {
            issues << "PSU power capacity is missing.";
        } else if (draw > psu.powerCapacity) {
            issues << QString("Insufficient PSU power: required %1 W, available %2 W.")
                          .arg(draw)
                          .arg(psu.powerCapacity);
        }
    }

    return issues;
}
