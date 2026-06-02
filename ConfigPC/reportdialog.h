#ifndef REPORTDIALOG_H
#define REPORTDIALOG_H

#include <QDialog>
#include <QStringList>

class QLabel;

class ReportDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ReportDialog(const QStringList &issues, QWidget *parent = nullptr);
};

#endif // REPORTDIALOG_H
