#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "buildmanager.h"
#include "compatibilitychecker.h"
#include "componentrepository.h"
#include "jsonstorageadapter.h"

#include <QMainWindow>
#include <QMap>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QLabel;
class QPushButton;
class QStackedWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void setupUiControls();
    void connectSignals();
    void loadData();
    void updateSummaryUi();
    void selectComponentForCategory(const QString &category);
    void saveBuild();
    QString buildFilePath() const;
    QString catalogFilePath() const;

    Ui::MainWindow *ui;
    QMap<QString, QLabel *> m_slotLabels;
    QPushButton *m_checkButton;
    QPushButton *m_clearButton;
    QLabel *m_totalPriceLabel;
    QLabel *m_totalPowerLabel;

    QStackedWidget *m_stack;
    QWidget *m_mainPage;
    QWidget *m_reportPage;
    QLabel *m_reportText;
    QPushButton *m_backButton;

    BuildManager m_buildManager;
    ComponentRepository m_repository;
    CompatibilityChecker m_checker;
    JsonStorageAdapter m_storage;
    bool m_isDirty = false;
};
#endif // MAINWINDOW_H
