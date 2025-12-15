
#ifndef PHONEBOOK_H
#define PHONEBOOK_H
#include "Contact.h"

class PhoneBook {
    QList <Contact> contacts;
    public:
    PhoneBook();
    PhoneBook(const QList <Contact> &);
    PhoneBook(const PhoneBook &);
            //Методы
    bool addContact(QString &FirstName, QString &LastName,
        QString &Surname, QString &email,
        QList <QString> &numbers, BirthDate &birth);
    bool removeContact(int &ind);

    bool editFirstName(int &index, QString &);
    bool editLastName(int &index, QString &);
    bool editSurname(int &index, QString &);
    bool editEmail(int &index, QString &);
    bool editNumber(int &index, QString &);
    bool editBirthDate(int &index, BirthDate &date);
    // Сортировка
    void sortByName();      // Сортировка по имени
    void sortByLastName();  // Сортировка по фамилии
    void sortByEmail();     // Сортировка по email
    // Поиск
    QList<Contact> searchContacts(const QString& query) const;
    // Сохранение в файл
    bool SaveInFile(const QString& fileName);

    QList<Contact> getAllContacts() const;
    int getContactCount() const;
    Contact* getContact(int index);
};



#endif //PHONEBOOK_H
