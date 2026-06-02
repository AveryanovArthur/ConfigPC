#include "catalogdialog.h"

#include <QDialogButtonBox>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

CatalogDialog::CatalogDialog(const QString &category, const QList<Component> &components, QWidget *parent)
    : QDialog(parent)
    , m_table(new QTableWidget(this))
    , m_saveButton(nullptr)
    , m_components(components)
{
    setWindowTitle(QString("Select %1").arg(category));
    resize(700, 420);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Choose a component and press Save.", this));

    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"ID", "Name", "Price", "Draw", "Socket/Power"});
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    fillTable(components);
    layout->addWidget(m_table);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, this);
    m_saveButton = buttonBox->button(QDialogButtonBox::Save);
    m_saveButton->setEnabled(false);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, [this]() {
        m_saveButton->setEnabled(m_table->currentRow() >= 0);
    });
    layout->addWidget(buttonBox);
}

Component CatalogDialog::selectedComponent() const
{
    const int row = m_table->currentRow();
    if (row < 0 || row >= m_components.size()) {
        return Component{};
    }
    return m_components.at(row);
}

void CatalogDialog::fillTable(const QList<Component> &components)
{
    m_table->setRowCount(components.size());
    for (int row = 0; row < components.size(); ++row) {
        const Component &component = components.at(row);
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(component.id)));
        m_table->setItem(row, 1, new QTableWidgetItem(component.name));
        m_table->setItem(row, 2, new QTableWidgetItem(QString::number(component.price)));
        m_table->setItem(row, 3, new QTableWidgetItem(QString::number(component.powerDraw)));

        QString details;
        if (component.isPsu()) {
            details = QString("%1 W capacity").arg(component.powerCapacity);
        } else if (!component.socket.isEmpty()) {
            details = component.socket;
        } else {
            details = "N/A";
        }
        m_table->setItem(row, 4, new QTableWidgetItem(details));
    }
}
