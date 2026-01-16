#include "PhoneBook.h"
using namespace Qt;
#include "mainwindow.h"
#include <QApplication>
#include "DbManager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Пытаемся подключиться к БД
    if (!DbManager::instance().initialize()) {
        // Если не удалось подключиться, показываем сообщение
        // но все равно запускаем приложение (будет работать только с файлом)
        QMessageBox::warning(nullptr, "Предупреждение",
                            "Не удалось подключиться к базе данных.\n"
                            "Приложение будет работать только с файловым хранилищем.");
    }

    mainwindow window;
    window.show();
    return app.exec();
}
