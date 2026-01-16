#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QApplication>
#include "Contact.h"
#include "PhoneBook.h"

class DbManager : public QObject
{
    Q_OBJECT

public:
    static DbManager& instance();

    bool initialize();
    bool isConnected() const { return m_isConnected; }

    // Основные операции
    bool saveContact(const Contact& contact, int* savedId = nullptr);
    bool updateContact(const Contact& contact);
    bool deleteContact(int contactId);
    QList<Contact> loadAllContacts();

    // Резервное сохранение в файл
    bool backupToFile(const QString& fileName);

private:
    DbManager(QObject* parent = nullptr);
    ~DbManager();

    bool createTables();

    QSqlDatabase m_database;
    bool m_isConnected;
    static DbManager* m_instance;
};

#endif // DBMANAGER_H
