#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "PhoneBook.h"
#include "contactdialog.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class mainwindow;
}
QT_END_NAMESPACE

class mainwindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit mainwindow(QWidget *parent = nullptr);
    ~mainwindow();

private slots:
    // Слоты для кнопок
    void on_btnAdd_clicked();
    void on_btnEdit_clicked();
    void on_btnDelete_clicked();
    void on_btnSearch_clicked();
    void on_comboSort_currentIndexChanged(int index);

    // Слоты для меню
    void on_actionSave_triggered();

private:
    Ui::mainwindow *ui;
    PhoneBook phoneBook;  // телефонная книга

    // Вспомогательные методы
    void updateTable();  // Обновить таблицу контактов
    void clearTable();   // Очистить таблицу
    void showSearchResults(const QList<Contact>& contacts); //Показать результаты поиска
    void loadFromDatabase();
    // Метод для получения выбранного контакта
    int getSelectedContactIndex() const;
    int getActualContactIndex(int tableRow) const;
    // Метод для добавления тестовых данных
    void addSampleData();

};

#endif // MAINWINDOW_H
