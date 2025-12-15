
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
        QString &number);
    bool removeContact(int &ind);

    bool editFirstName(int &index, QString &);
    bool editLastName(int &index, QString &);
    bool editSurname(int &index, QString &);
    bool editEmail(int &index, QString &);
    bool editNumber(int &index, QString &);
    bool editBirthDate(int &index, BirthDate &date);

    bool SaveInFile(const QString& fileName);
};



#endif //PHONEBOOK_H
