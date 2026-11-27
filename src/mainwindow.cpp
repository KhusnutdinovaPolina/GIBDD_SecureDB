#include "mainwindow.h"
#include "adddialog.h" // Подключаем новую форму
#include "auth.h"
#include "database.h"
#include "processing.h"
#include <QHeaderView>
#include <cstring>
#include <vector>
#include <QInputDialog> // Для запроса суммы и причины штрафа

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("ГИБДД: Безопасная база данных");
    resize(1000, 600);

    setupLoginUI();
}

void MainWindow::setupLoginUI() {
    loginWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(loginWidget);

    QLabel *title = new QLabel("Авторизация в системе ГИБДД", this);
    title->setStyleSheet("font-size: 20px; font-weight: bold; margin-bottom: 20px;");
    title->setAlignment(Qt::AlignCenter);

    loginEdit = new QLineEdit(this);
    loginEdit->setPlaceholderText("Логин");
    loginEdit->setFixedWidth(300);

    passwordEdit = new QLineEdit(this);
    passwordEdit->setPlaceholderText("Пароль");
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setFixedWidth(300);

    QPushButton *loginBtn = new QPushButton("Войти", this);
    loginBtn->setFixedWidth(300);
    loginBtn->setStyleSheet("padding: 10px; font-size: 16px; background-color: #2E86C1; color: white; border-radius: 5px;");

    layout->addStretch();
    layout->addWidget(title, 0, Qt::AlignCenter);
    layout->addWidget(loginEdit, 0, Qt::AlignCenter);
    layout->addWidget(passwordEdit, 0, Qt::AlignCenter);
    layout->addWidget(loginBtn, 0, Qt::AlignCenter);
    layout->addStretch();

    connect(loginBtn, &QPushButton::clicked, this, &MainWindow::onLoginClicked);

    setCentralWidget(loginWidget);
}

void MainWindow::onLoginClicked() {
    std::string login = loginEdit->text().toStdString();
    std::string pass = passwordEdit->text().toStdString();

    if (authenticate(login, pass, currentUser)) {
        isLoggedIn = true;
        setupMainUI();
    } else {
        QMessageBox::warning(this, "Ошибка", "Неверный логин или пароль!");
    }
}

void MainWindow::setupMainUI() {
    tabs = new QTabWidget(this);

    // ВКЛАДКА 1: БАЗА ДАННЫХ
    QWidget *dbTab = new QWidget(this);
    QVBoxLayout *dbLayout = new QVBoxLayout(dbTab);
    // Добавляем кнопку "Выход" в правый верхний угол вкладок
    QPushButton *logoutBtn = new QPushButton("Выйти", this);
    tabs->setCornerWidget(logoutBtn, Qt::TopRightCorner);

    connect(logoutBtn, &QPushButton::clicked, this, &MainWindow::onLogoutClicked);

    // Строка поиска
    QHBoxLayout *searchLayout = new QHBoxLayout();
    QLineEdit *searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Введите марку для поиска...");
    QPushButton *searchBtn = new QPushButton("Найти", this);
    searchLayout->addWidget(searchEdit);
    searchLayout->addWidget(searchBtn);

    // Таблица
    table = new QTableWidget(this);
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"ФИО владельца", "Марка", "№ Машины", "Дата выпуска", "Техосмотр"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);

    // Кнопки управления
    QHBoxLayout *btnLayout = new QHBoxLayout();
    QPushButton *refreshBtn = new QPushButton("Обновить", this);
    QPushButton *addBtn = new QPushButton("Добавить", this);
    QPushButton *editBtn = new QPushButton("Изменить ФИО", this);
    QPushButton *deleteBtn = new QPushButton("Удалить", this);
    QPushButton *sortBtn = new QPushButton("Сортировать", this);
    QPushButton *expiredBtn = new QPushButton("Удалить старые ТО", this);

    btnLayout->addWidget(sortBtn);
    btnLayout->addWidget(expiredBtn);

    btnLayout->addWidget(refreshBtn);
    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(editBtn);
    btnLayout->addWidget(deleteBtn);
    btnLayout->addStretch();

    dbLayout->addLayout(searchLayout);
    dbLayout->addWidget(table);
    dbLayout->addLayout(btnLayout);
    tabs->addTab(dbTab, "База данных");

    //  ВКЛАДКА 2: ОТЧЕТЫ
    QWidget *reportTab = new QWidget(this);
    QVBoxLayout *repLayout = new QVBoxLayout(reportTab);
    QPushButton *createRepBtn = new QPushButton("Сформировать отчет (ФИО + ТО)", this);
    createRepBtn->setFixedSize(250, 40);
    repLayout->addWidget(createRepBtn);
    repLayout->addStretch();
    tabs->addTab(reportTab, "Отчеты");

    // Подключение кнопок
    connect(refreshBtn, &QPushButton::clicked, this, &MainWindow::onRefreshClicked);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddClicked);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
    connect(createRepBtn, &QPushButton::clicked, this, &MainWindow::onCreateReportClicked);

    // Подключение поиска
    connect(searchBtn, &QPushButton::clicked, [this, searchEdit]() {
        std::vector<CarRecord> found;
        if (searchByBrand(searchEdit->text().toStdString(), found)) {
            table->setRowCount(found.size());
            for (size_t i = 0; i < found.size(); ++i) {
                table->setItem(i, 0, new QTableWidgetItem(found[i].fio));
                table->setItem(i, 1, new QTableWidgetItem(found[i].brand));
                table->setItem(i, 2, new QTableWidgetItem(found[i].plate));
                table->setItem(i, 3, new QTableWidgetItem(found[i].issueDate));
                table->setItem(i, 4, new QTableWidgetItem(found[i].lastTechDate));
            }
        }
    });

    // Подключение изменения ФИО
    connect(editBtn, &QPushButton::clicked, [this]() {
        int row = table->currentRow();
        if (row < 0) {
            QMessageBox::warning(this, "Внимание", "Выберите запись в таблице!");
            return;
        }
        QString plate = table->item(row, 2)->text(); // Берем номер из 2-й колонки
        bool ok;
        QString newFio = QInputDialog::getText(this, "Изменение ФИО",
            "Введите новое ФИО для " + plate + ":", QLineEdit::Normal, "", &ok);
        if (ok && !newFio.isEmpty()) {
            if (updateOwnerByPlate(plate.toStdString(), newFio.toStdString())) {
                loadDatabaseToTable();
                QMessageBox::information(this, "Успех", "ФИО обновлено!");
            }
        }
    });

    Role userRole = static_cast<Role>(currentUser.role);

    if (userRole == Role::DPS) {
        // ДПС не может добавлять, менять, удалять
        addBtn->hide();
        editBtn->hide();
        deleteBtn->hide();
        sortBtn->hide();
        expiredBtn->hide();

        // Добавляем кнопку "Выписать штраф"
        QPushButton *fineBtn = new QPushButton("Выписать штраф", this);
        btnLayout->insertWidget(0, fineBtn);

        connect(fineBtn, &QPushButton::clicked, [this]() {
            int row = table->currentRow();
            if (row < 0) {
                QMessageBox::warning(this, "Внимание", "Выберите машину!");
                return;
            }
            QString plate = table->item(row, 2)->text();
            bool ok;
            int amount = QInputDialog::getInt(this, "Штраф", "Сумма:", 500, 1, 1000000, 100, &ok);
            if (ok) {
                QString reason = QInputDialog::getText(this, "Штраф", "Причина:", QLineEdit::Normal, "", &ok);
                if (ok) {
                    writeFine(plate.toStdString(), amount, reason.toStdString());
                    QMessageBox::information(this, "Успех", "Штраф выписан!");
                }
            }
        });
    }
    else if (userRole == Role::MRTO) {
        // МРЭО не может удалять и чистить старые ТО
        deleteBtn->hide();
        expiredBtn->hide();
    }

    setCentralWidget(tabs);
    loadDatabaseToTable();
}

void MainWindow::loadDatabaseToTable() {
    std::vector<CarRecord> records;
    if (readAll(records)) {
        table->setRowCount(records.size());
        for (size_t i = 0; i < records.size(); ++i) {
            table->setItem(i, 0, new QTableWidgetItem(records[i].fio));
            table->setItem(i, 1, new QTableWidgetItem(records[i].brand));
            table->setItem(i, 2, new QTableWidgetItem(records[i].plate));
            table->setItem(i, 3, new QTableWidgetItem(records[i].issueDate));
            table->setItem(i, 4, new QTableWidgetItem(records[i].lastTechDate));
        }
    }
}

void MainWindow::onRefreshClicked() {
    loadDatabaseToTable();
}

void MainWindow::onAddClicked() {
    AddDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        CarRecord r = dialog.getRecord();
        if (addRecord(r)) {
            loadDatabaseToTable();
            QMessageBox::information(this, "Успех", "Запись добавлена!");
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось сохранить запись.");
        }
    }
}

void MainWindow::onDeleteClicked() {
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите запись в таблице для удаления.");
        return;
    }

    auto reply = QMessageBox::question(this, "Подтверждение", "Вы уверены, что хотите удалить эту запись?",
                                       QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        if (deleteRecordByIndex(row)) {
            loadDatabaseToTable();
            QMessageBox::information(this, "Успех", "Запись удалена!");
        } else {
            QMessageBox::critical(this, "Ошибка", "Не удалось удалить запись.");
        }
    }
}

void MainWindow::onCreateReportClicked() {
    if (createReportFile()) {
        QMessageBox::information(this, "Успех", "Отчет успешно сформирован (data/report.bin)!");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сформировать отчет.");
    }
}

void MainWindow::onLogoutClicked() {
    // Сбрасываем текущего пользователя
    currentUser = UserRecord();
    isLoggedIn = false;

    // Создаем экран авторизации заново
    setupLoginUI();
}