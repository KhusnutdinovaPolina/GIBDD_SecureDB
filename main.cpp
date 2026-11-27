#include <QApplication>
#include "mainwindow.h"
#include "utils.h"
#include "auth.h"
#include "database.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Инициализация файлов при старте
    ensureDataDir();
    initUsersIfNeeded();
    ensureDbExists();

    // Создаем и показываем главное окно
    MainWindow window;
    window.show();

    return app.exec();
}