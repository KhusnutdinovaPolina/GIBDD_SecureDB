#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QTabWidget>
#include "models.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

    private slots:
        void onLoginClicked();
    void onLogoutClicked();
    void onAddClicked();
    void onDeleteClicked();
    void onRefreshClicked();
    void onCreateReportClicked();

private:
    void setupLoginUI();
    void setupMainUI();
    void loadDatabaseToTable();

    UserRecord currentUser;
    bool isLoggedIn = false;

    QLineEdit *loginEdit;
    QLineEdit *passwordEdit;
    QWidget *loginWidget;
    QTabWidget *tabs;
    QTableWidget *table;
};