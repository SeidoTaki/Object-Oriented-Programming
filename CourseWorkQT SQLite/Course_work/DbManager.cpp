#include "DbManager.h"
#include <QDir>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlRecord>

DbManager* DbManager::m_instance = nullptr;

DbManager& DbManager::instance()
{
    if (!m_instance) {
        m_instance = new DbManager(qApp);
    }
    return *m_instance;
}

DbManager::DbManager(QObject* parent)
    : QObject(parent), m_isConnected(false)
{
}

DbManager::~DbManager()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}

bool DbManager::initialize()
{
    // Подключаемся к SQLite базе данных
    m_database = QSqlDatabase::addDatabase("QSQLITE", "phonebook_connection");
    m_database.setDatabaseName("phonebook.db");

    if (!m_database.open()) {
        QMessageBox::critical(nullptr, "Ошибка подключения",
                             "Не удалось подключиться к базе данных:\n" +
                             m_database.lastError().text());
        m_isConnected = false;
        return false;
    }

    m_isConnected = true;

    // Создаем таблицы
    if (!createTables()) {
        QMessageBox::warning(nullptr, "Предупреждение",
                            "Не удалось создать таблицы в базе данных");
        return false;
    }

    return true;
}

bool DbManager::createTables()
{
    QSqlQuery query(m_database);

    // Таблица контактов
    QString createContactsTable =
        "CREATE TABLE IF NOT EXISTS contacts ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "first_name TEXT NOT NULL,"
        "last_name TEXT NOT NULL,"
        "surname TEXT NOT NULL,"
        "email TEXT NOT NULL,"
        "birth_day INTEGER NOT NULL,"
        "birth_month INTEGER NOT NULL,"
        "birth_year INTEGER NOT NULL,"
        "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
        ")";

    if (!query.exec(createContactsTable)) {
        qDebug() << "Ошибка создания таблицы contacts:" << query.lastError();
        return false;
    }

    // Таблица телефонов (один контакт может иметь несколько номеров)
    QString createPhonesTable =
        "CREATE TABLE IF NOT EXISTS phones ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "contact_id INTEGER NOT NULL,"
        "phone_number TEXT NOT NULL,"
        "FOREIGN KEY (contact_id) REFERENCES contacts(id) ON DELETE CASCADE"
        ")";

    if (!query.exec(createPhonesTable)) {
        qDebug() << "Ошибка создания таблицы phones:" << query.lastError();
        return false;
    }

    return true;
}

bool DbManager::saveContact(const Contact& contact, int* savedId)
{
    if (!m_isConnected) return false;

    QSqlQuery query(m_database);

    // Начинаем транзакцию
    m_database.transaction();

    // Сохраняем основную информацию о контакте
    query.prepare(
        "INSERT INTO contacts (first_name, last_name, surname, email, "
        "birth_day, birth_month, birth_year) "
        "VALUES (:first_name, :last_name, :surname, :email, "
        ":birth_day, :birth_month, :birth_year)"
    );

    query.bindValue(":first_name", contact.getFirstName());
    query.bindValue(":last_name", contact.getLastName());
    query.bindValue(":surname", contact.getSurname());
    query.bindValue(":email", contact.getEmail());

    BirthDate birthDate = contact.getBirthDate();
    query.bindValue(":birth_day", birthDate.getDay());
    query.bindValue(":birth_month", birthDate.getMonth());
    query.bindValue(":birth_year", birthDate.getYear());

    if (!query.exec()) {
        m_database.rollback();
        qDebug() << "Ошибка сохранения контакта:" << query.lastError();
        return false;
    }

    // Получаем ID только что вставленного контакта
    int contactId = query.lastInsertId().toInt();

    // Если передан указатель, сохраняем ID
    if (savedId) {
        *savedId = contactId;
    }

    // Сохраняем все телефонные номера
    QList<QString> phones = contact.getNumber();
    for (const QString& phone : phones) {
        query.prepare(
            "INSERT INTO phones (contact_id, phone_number) "
            "VALUES (:contact_id, :phone_number)"
        );
        query.bindValue(":contact_id", contactId);
        query.bindValue(":phone_number", phone);

        if (!query.exec()) {
            m_database.rollback();
            qDebug() << "Ошибка сохранения телефона:" << query.lastError();
            return false;
        }
    }

    m_database.commit();
    return true;
}

bool DbManager::updateContact(const Contact& contact)
{
    if (!m_isConnected) return false;

    int contactId = contact.getIndex();
    if (contactId <= 0) {
        qDebug() << "Нельзя обновить контакт без ID (ID =" << contactId << ")";
        return false;
    }

    QSqlQuery query(m_database);

    // Начинаем транзакцию
    m_database.transaction();

    // Обновляем основную информацию о контакте
    query.prepare(
        "UPDATE contacts SET "
        "first_name = :first_name, "
        "last_name = :last_name, "
        "surname = :surname, "
        "email = :email, "
        "birth_day = :birth_day, "
        "birth_month = :birth_month, "
        "birth_year = :birth_year "
        "WHERE id = :id"
    );

    query.bindValue(":first_name", contact.getFirstName());
    query.bindValue(":last_name", contact.getLastName());
    query.bindValue(":surname", contact.getSurname());
    query.bindValue(":email", contact.getEmail());

    BirthDate birthDate = contact.getBirthDate();
    query.bindValue(":birth_day", birthDate.getDay());
    query.bindValue(":birth_month", birthDate.getMonth());
    query.bindValue(":birth_year", birthDate.getYear());
    query.bindValue(":id", contactId);

    if (!query.exec()) {
        m_database.rollback();
        qDebug() << "Ошибка обновления контакта:" << query.lastError();
        return false;
    }

    // Удаляем старые телефоны
    query.prepare("DELETE FROM phones WHERE contact_id = :contact_id");
    query.bindValue(":contact_id", contactId);

    if (!query.exec()) {
        m_database.rollback();
        qDebug() << "Ошибка удаления старых телефонов:" << query.lastError();
        return false;
    }

    // Добавляем новые телефоны
    QList<QString> phones = contact.getNumber();
    for (const QString& phone : phones) {
        query.prepare(
            "INSERT INTO phones (contact_id, phone_number) "
            "VALUES (:contact_id, :phone_number)"
        );
        query.bindValue(":contact_id", contactId);
        query.bindValue(":phone_number", phone);

        if (!query.exec()) {
            m_database.rollback();
            qDebug() << "Ошибка сохранения новых телефонов:" << query.lastError();
            return false;
        }
    }

    m_database.commit();
    qDebug() << "Контакт с ID" << contactId << "успешно обновлен в БД";
    return true;
}

bool DbManager::deleteContact(int contactId)
{
    if (!m_isConnected) {
        qDebug() << "Нет подключения к БД";
        return false;
    }

    qDebug() << "Попытка удалить контакт с ID:" << contactId;

    QSqlQuery query(m_database);
    query.prepare("DELETE FROM contacts WHERE id = :id");
    query.bindValue(":id", contactId);

    if (!query.exec()) {
        qDebug() << "Ошибка удаления контакта:" << query.lastError().text();
        return false;
    }

    int rowsAffected = query.numRowsAffected();
    qDebug() << "Удалено строк:" << rowsAffected;

    return rowsAffected > 0;
}

QList<Contact> DbManager::loadAllContacts()
{
    QList<Contact> contacts;

    if (!m_isConnected) return contacts;

    QSqlQuery contactQuery(m_database);
    contactQuery.prepare("SELECT * FROM contacts ORDER BY last_name, first_name");

    if (!contactQuery.exec()) {
        qDebug() << "Ошибка загрузки контактов:" << contactQuery.lastError();
        return contacts;
    }

    while (contactQuery.next()) {
        // Создаем BirthDate
        int day = contactQuery.value("birth_day").toInt();
        int month = contactQuery.value("birth_month").toInt();
        int year = contactQuery.value("birth_year").toInt();
        BirthDate birthDate(year, month, day);

        // Загружаем телефоны для этого контакта
        QList<QString> phones;
        int contactId = contactQuery.value("id").toInt();

        QSqlQuery phoneQuery(m_database);
        phoneQuery.prepare("SELECT phone_number FROM phones WHERE contact_id = :contact_id");
        phoneQuery.bindValue(":contact_id", contactId);

        if (phoneQuery.exec()) {
            while (phoneQuery.next()) {
                phones.append(phoneQuery.value("phone_number").toString());
            }
        }

        // Создаем объект Contact с ID из БД
        QString firstName = contactQuery.value("first_name").toString();
        QString lastName = contactQuery.value("last_name").toString();
        QString surname = contactQuery.value("surname").toString();
        QString email = contactQuery.value("email").toString();

        // Используем конструктор с ID
        Contact contact(contactId, firstName, lastName, surname, email, phones, birthDate);
        contacts.append(contact);
    }

    return contacts;
}

bool DbManager::backupToFile(const QString& fileName)
{
    if (!m_isConnected) return false;

    // Загружаем все контакты из БД
    QList<Contact> contacts = loadAllContacts();

    if (contacts.isEmpty()) {
        qDebug() << "Нет контактов для сохранения в файл";
        return true; // Пустой файл - это нормально
    }

    // Создаем временный PhoneBook и добавляем в него контакты
    PhoneBook tempBook;

    for (const Contact& contact : contacts) {
        QString firstName = contact.getFirstName();
        QString lastName = contact.getLastName();
        QString surname = contact.getSurname();
        QString email = contact.getEmail();
        QList<QString> numbers = contact.getNumber();
        BirthDate birthDate = contact.getBirthDate();

        // Используем addContact из PhoneBook (он уже есть в вашем коде)
        tempBook.addContact(firstName, lastName, surname, email, numbers, birthDate);
    }

    // Используем существующий метод SaveInFile из PhoneBook
    return tempBook.SaveInFile(fileName);
}
