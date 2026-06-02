#include "mainwindow.h"
#include "catalogdialog.h"
#include "./ui_mainwindow.h"

#include <QApplication>
#include <QCloseEvent>
#include <QCoreApplication>
#include <QDir>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_checkButton(nullptr)
    , m_clearButton(nullptr)
    , m_totalPriceLabel(nullptr)
    , m_totalPowerLabel(nullptr)
    , m_stack(nullptr)
    , m_mainPage(nullptr)
    , m_reportPage(nullptr)
    , m_reportText(nullptr)
    , m_backButton(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("ConfigPC - Build Constructor");
    resize(900, 560);

    setupUiControls();
    connectSignals();
    loadData();
    updateSummaryUi();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_isDirty) {
        const auto answer = QMessageBox::question(
            this,
            "Unsaved changes",
            "Configuration has changed. Save before exit?",
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel,
            QMessageBox::Yes
            );

        if (answer == QMessageBox::Cancel) {
            event->ignore();
            return;
        }
        if (answer == QMessageBox::Yes) {
            saveBuild();
        }
    }
    event->accept();
}

void MainWindow::setupUiControls()
{
    auto *root = new QWidget(this);
    auto *layout = new QVBoxLayout(root);
    layout->setSpacing(10);

    m_stack = new QStackedWidget(root);
    m_mainPage = new QWidget(m_stack);
    m_reportPage = new QWidget(m_stack);
    m_stack->addWidget(m_mainPage);
    m_stack->addWidget(m_reportPage);

    // Main page
    {
        auto *mainLayout = new QVBoxLayout(m_mainPage);
        mainLayout->setSpacing(10);

        auto *title = new QLabel("Main Build Screen", m_mainPage);
        title->setStyleSheet("font-size: 20px; font-weight: 600;");
        mainLayout->addWidget(title);

        auto *grid = new QGridLayout();
        const QStringList categories = {"CPU", "Motherboard", "GPU", "PSU"};
        for (int i = 0; i < categories.size(); ++i) {
            const QString category = categories.at(i);
            auto *nameLabel = new QLabel(category + ":", m_mainPage);
            auto *valueLabel = new QLabel("Not selected", m_mainPage);
            auto *button = new QPushButton("Select / Change", m_mainPage);

            m_slotLabels.insert(category, valueLabel);
            button->setProperty("category", category);
            connect(button, &QPushButton::clicked, this, [this, button]() {
                selectComponentForCategory(button->property("category").toString());
            });

            grid->addWidget(nameLabel, i, 0);
            grid->addWidget(valueLabel, i, 1);
            grid->addWidget(button, i, 2);
        }
        mainLayout->addLayout(grid);

        m_totalPriceLabel = new QLabel(m_mainPage);
        m_totalPowerLabel = new QLabel(m_mainPage);
        mainLayout->addWidget(m_totalPriceLabel);
        mainLayout->addWidget(m_totalPowerLabel);

        auto *actionRow = new QHBoxLayout();
        m_checkButton = new QPushButton("Check compatibility", m_mainPage);
        m_clearButton = new QPushButton("Clear build", m_mainPage);
        actionRow->addWidget(m_checkButton);
        actionRow->addWidget(m_clearButton);
        actionRow->addStretch();
        mainLayout->addLayout(actionRow);
        mainLayout->addStretch();
    }

    // Report page
    {
        auto *reportLayout = new QVBoxLayout(m_reportPage);
        reportLayout->setSpacing(10);

        auto *title = new QLabel("Compatibility report", m_reportPage);
        title->setStyleSheet("font-size: 20px; font-weight: 600;");
        reportLayout->addWidget(title);

        m_reportText = new QLabel(m_reportPage);
        m_reportText->setWordWrap(true);
        m_reportText->setMinimumHeight(140);
        reportLayout->addWidget(m_reportText, 1);

        auto *row = new QHBoxLayout();
        m_backButton = new QPushButton("Back", m_reportPage);
        row->addWidget(m_backButton);
        row->addStretch();
        reportLayout->addLayout(row);
    }

    layout->addWidget(m_stack);
    setCentralWidget(root);
}

void MainWindow::connectSignals()
{
    connect(m_clearButton, &QPushButton::clicked, this, [this]() {
        m_buildManager.clearBuild();
        m_isDirty = true;
        updateSummaryUi();
        if (m_stack) {
            m_stack->setCurrentWidget(m_mainPage);
        }
    });

    connect(m_checkButton, &QPushButton::clicked, this, [this]() {
        const QStringList issues = m_checker.validate(m_buildManager);
        if (!m_reportText) {
            return;
        }

        if (issues.isEmpty()) {
            m_reportText->setStyleSheet("color: #168f16; font-weight: 600;");
            m_reportText->setText("No issues found. Build is compatible.");
        } else {
            m_reportText->setStyleSheet("color: #b00020; font-weight: 600;");
            m_reportText->setText("Issues detected:\n- " + issues.join("\n- "));
        }

        if (m_stack) {
            m_stack->setCurrentWidget(m_reportPage);
        }
    });

    connect(m_backButton, &QPushButton::clicked, this, [this]() {
        if (m_stack) {
            m_stack->setCurrentWidget(m_mainPage);
        }
    });
}

void MainWindow::loadData()
{
    QString catalogError;
    if (!m_repository.loadCatalog(catalogFilePath(), catalogError)) {
        QMessageBox::critical(this, "Catalog error", catalogError);
        return;
    }

    QString loadError;
    if (!m_storage.loadCurrentBuild(buildFilePath(), m_repository, m_buildManager, loadError)) {
        QMessageBox::warning(this, "Build load warning", loadError);
    }
    m_isDirty = false;
}

void MainWindow::updateSummaryUi()
{
    const QStringList categories = {"CPU", "Motherboard", "GPU", "PSU"};
    for (const QString &category : categories) {
        QLabel *label = m_slotLabels.value(category);
        if (!label) {
            continue;
        }
        if (!m_buildManager.hasComponent(category)) {
            label->setText("Not selected");
            continue;
        }

        const Component component = m_buildManager.component(category);
        QString suffix;
        if (category == "PSU" && component.powerCapacity > 0) {
            suffix = QString(" (%1 W capacity)").arg(component.powerCapacity);
        } else if (component.powerDraw > 0) {
            suffix = QString(" (%1 W)").arg(component.powerDraw);
        }
        label->setText(QString("%1 | %2 UAH%3").arg(component.name).arg(component.price).arg(suffix));
    }

    m_totalPriceLabel->setText(QString("Total price: %1 UAH").arg(m_buildManager.totalPrice()));
    m_totalPowerLabel->setText(QString("Estimated power draw: %1 W").arg(m_buildManager.totalPowerDraw()));
    m_checkButton->setEnabled(m_buildManager.selectedCount() >= 2);
}

void MainWindow::selectComponentForCategory(const QString &category)
{
    const QList<Component> options = m_repository.componentsByCategory(category);
    if (options.isEmpty()) {
        QMessageBox::warning(this, "No components", QString("No components for category %1").arg(category));
        return;
    }

    CatalogDialog dialog(category, options, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const Component selected = dialog.selectedComponent();
    if (!selected.isValid()) {
        return;
    }

    if (selected.category.compare(category, Qt::CaseInsensitive) != 0) {
        QMessageBox::warning(this, "Category mismatch", "Selected component does not match target slot.");
        return;
    }

    m_buildManager.setComponent(category, selected);
    m_isDirty = true;
    updateSummaryUi();
}

void MainWindow::saveBuild()
{
    QString error;
    if (!m_storage.saveCurrentBuild(buildFilePath(), m_buildManager, error)) {
        QMessageBox::warning(this, "Save failed", error);
        return;
    }
    m_isDirty = false;
}

QString MainWindow::buildFilePath() const
{
    QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (base.isEmpty()) {
        base = QCoreApplication::applicationDirPath();
    }
    QDir dir(base);
    dir.mkpath(".");
    return base + "/current_build.json";
}

QString MainWindow::catalogFilePath() const
{
    return QCoreApplication::applicationDirPath() + "/data/components.json";
}
