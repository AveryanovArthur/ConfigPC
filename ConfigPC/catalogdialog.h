#ifndef CATALOGDIALOG_H
#define CATALOGDIALOG_H

#include "component.h"

#include <QDialog>
#include <QList>

class QLabel;
class QPushButton;
class QTableWidget;

class CatalogDialog : public QDialog
{
    Q_OBJECT

public:
    CatalogDialog(const QString &category, const QList<Component> &components, QWidget *parent = nullptr);
    Component selectedComponent() const;

private:
    void fillTable(const QList<Component> &components);

    QTableWidget *m_table;
    QPushButton *m_saveButton;
    QList<Component> m_components;
};

#endif // CATALOGDIALOG_H
