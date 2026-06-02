#include "reportdialog.h"

#include <QDialogButtonBox>
#include <QLabel>
#include <QVBoxLayout>

ReportDialog::ReportDialog(const QStringList &issues, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Compatibility report");
    resize(480, 260);

    auto *layout = new QVBoxLayout(this);
    auto *label = new QLabel(this);
    label->setWordWrap(true);

    if (issues.isEmpty()) {
        label->setStyleSheet("color: #168f16; font-weight: 600;");
        label->setText("No issues found. Build is compatible.");
    } else {
        label->setStyleSheet("color: #b00020; font-weight: 600;");
        label->setText("Issues detected:\n- " + issues.join("\n- "));
    }

    layout->addWidget(label);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Close, this);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    layout->addWidget(buttonBox);
}
