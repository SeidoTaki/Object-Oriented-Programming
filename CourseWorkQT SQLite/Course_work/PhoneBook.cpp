//
// Created by Леонид Большаков on 28/10/25.
//

#include "PhoneBook.h"
#include <QTextStream>
#include <QIODevice>
#include <QFileDevice>
#include <algorithm>
#include <QtSql>

PhoneBook::PhoneBook() {
}

PhoneBook::PhoneBook(const QList<Contact> &) {
}

PhoneBook::PhoneBook(const PhoneBook &) {
}

bool PhoneBook::addContact(QString &FirstName, QString &LastName, QString &Surname, QString &email,
    QList <QString> &numbers, BirthDate &birth) {
    // Создаем временный контакт для валидации
       Contact tempContact;

       if (!tempContact.ValidationName(FirstName)) {
           qDebug() << "Некорректное имя" << Qt::endl;
           return false;
       }

       if (!tempContact.ValidationName(LastName)) {
           qDebug() << "Некорректная фамилия" << Qt::endl;
           return false;
       }

       if (!tempContact.ValidationName(Surname)) {
           qDebug() << "Некорректное отчество" << Qt::endl;
           return false;
       }

       if (!tempContact.ValidationEmail(email)) {
           qDebug() << "Некорректный email" << Qt::endl;
           return false;
       }

       for (QString num : numbers){
            if (!tempContact.ValidationNumber(num)) {
                qDebug() << "Некорректный номер телефона" << Qt::endl;
                return false;
            }
       }



       // Все проверки пройдены, создаем контакт
       Contact newContact(FirstName, LastName, Surname, email, numbers, birth);
       contacts.push_back(newContact);

       qDebug() << "Новый контакт создан успешно" << Qt::endl;
       return true;
   }

bool PhoneBook::removeContact(int &ind) {
    // Проверяем, что индекс в допустимых пределах
    if (ind >= 0 && ind < getContactCount()) {
        contacts.removeAt(ind);
        qDebug() << "Контакт удален из PhoneBook" << Qt::endl;
        return true;
    }
    qDebug() << "Ошибка: неверный индекс для удаления. Всего контактов:" << getContactCount() << ", запрошен индекс:" << ind << Qt::endl;
    return false;
}

// Методы редактирования
bool PhoneBook::editFirstName(int &index, QString &firstName) {
    if (index >= 0 && index < getContactCount()) {
        Contact tempContact;
        if (tempContact.ValidationName(firstName)){
            contacts[index].setFirstName(firstName);
            qDebug() << "Имя успешно изменено" << Qt::endl;
            return true;
        } else {
            qDebug() << "Некорректное имя для изменения" << Qt::endl;
            return false;
        }
    }
    return false;
}

bool PhoneBook::editLastName(int &index, QString &lastName) {
    if (index >= 0 && index < getContactCount()) {
        Contact tempContact;
        if (tempContact.ValidationName(lastName)){
            contacts[index].setLastName(lastName);
            qDebug() << "Фамилия успешно изменена" << Qt::endl;
            return true;
        } else {
            qDebug() << "Некорректное имя для изменения" << Qt::endl;
            return false;
        }
    }
    return false;
}

bool PhoneBook::editSurname(int &index, QString &surname) {
    if (index >= 0 && index < getContactCount()) {
        Contact tempContact;
        if (tempContact.ValidationName(surname)){
            contacts[index].setSurname(surname);
            qDebug() << "Отчество успешно изменено" << Qt::endl;
            return true;
        } else {
            qDebug() << "Некорректное имя для изменения" << Qt::endl;
            return false;
        }
    }
    return false;
}

bool PhoneBook::editEmail(int &index, QString &email) {
    if (index >= 0 && index < getContactCount()) {
        Contact tempContact;
        if (tempContact.ValidationEmail(email)){
            contacts[index].setEmail(email);
            qDebug() << "Почта успешно изменена" << Qt::endl;
            return true;
        } else {
            qDebug() << "Некорректная почта для изменения" << Qt::endl;
            return false;
        }
    }
    return false;
}

bool PhoneBook::editNumber(int &index, QString &number) {
    if (index >= 0 && index < getContactCount()) {
        Contact tempContact;
        if (tempContact.ValidationNumber(number)){
            contacts[index].setNumber(number);
            qDebug() << "Номер успешно изменен" << Qt::endl;
            return true;
        } else {
            qDebug() << "Некорректная почта для изменения" << Qt::endl;
            return false;
        }
    }
    return false;
}

bool PhoneBook::editBirthDate(int &index, BirthDate &date) {
    if (index >= 0 && index < contacts.size()) {
            contacts[index].setBirthDate(date);
            qDebug() << "Дата рождения успешно изменена" << Qt::endl;
            return true;
    }
    return false;
}

bool PhoneBook::SaveInFile(const QString &fileName) {
     QFile file(fileName);

     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
             return false;
         }
    QTextStream out(&file);
    // Настройка кодировки вывода в файл
    out.setCodec("UTF-8");
    for (Contact contact : contacts) {
        QString Line;
        Line += "|| " + QString::number(contact.getIndex()) + " | ";
        Line += contact.getFirstName() + " | ";
        Line += contact.getLastName() + " | ";
        Line += contact.getSurname() + " | ";
        Line += contact.getEmail() + " | ";
        BirthDate birth_date = contact.getBirthDate();
        Line += QString::number(birth_date.getDay()) + "." + QString::number(birth_date.getMonth()) + "." + QString::number(birth_date.getYear()) + " | ";
        QList<QString> numbers = contact.getNumber();
        QString numbersStr;
        for (int i = 0; i < numbers.size(); ++i) {
            numbersStr += numbers[i];
            if (i < numbers.size() - 1) {
                numbersStr += ", ";
            }
        }
        Line += numbersStr + " ||" ;
        out << Line << Qt::endl;
    }
    qDebug() << "Данные успешно сохранены в файл" << Qt::endl;
    file.close();
    return true;
}
// Методы сортировки
void PhoneBook::sortByName()
{
    std::sort(contacts.begin(), contacts.end(),
              [](const Contact& a, const Contact& b) {
                  return a.getFirstName().toLower() < b.getFirstName().toLower();
              });
}

void PhoneBook::sortByLastName()
{
    std::sort(contacts.begin(), contacts.end(),
              [](const Contact& a, const Contact& b) {
                  return a.getLastName().toLower() < b.getLastName().toLower();
              });
}

void PhoneBook::sortByEmail()
{
    std::sort(contacts.begin(), contacts.end(),
              [](const Contact& a, const Contact& b) {
                  return a.getEmail().toLower() < b.getEmail().toLower();
              });
}
// Поиск
QList<Contact> PhoneBook::searchContacts(const QString& query) const
{
    QList<Contact> results;
    QString searchQuery = query.toLower().trimmed();

    if (searchQuery.isEmpty()) {
        return contacts;  // Если запрос пустой, возвращаем все контакты
    }

    for (const Contact& contact : contacts) {
        // Ищем в различных полях контакта
        if (contact.getFirstName().toLower().contains(searchQuery) ||
            contact.getLastName().toLower().contains(searchQuery) ||
            contact.getSurname().toLower().contains(searchQuery) ||
            contact.getEmail().toLower().contains(searchQuery)) {

            results.append(contact);
        }

        // Также ищем в телефонных номерах
        QList<QString> numbers = contact.getNumber();
        for (const QString& number : numbers) {
            if (number.contains(searchQuery)) {
                results.append(contact);
                break;  // Не добавляем дубликаты
            }
        }
    }

    return results;
}


QList<Contact> PhoneBook::getAllContacts() const {
    return contacts;
}

int PhoneBook::getContactCount() const {
    return contacts.size();
}

Contact* PhoneBook::getContact(int index) {
    if (index >= 0 && index < contacts.size()) {
        return &contacts[index];
    }
    qDebug() << "Ошибка: индекс" << index << "выходит за пределы списка контактов (размер:" << contacts.size() << ")";
    return nullptr;
}
