//
// Created by Леонид Большаков on 28/10/25.
//

#include "PhoneBook.h"
#include <QTextStream>
#include <QIODevice>
#include <QFileDevice>
PhoneBook::PhoneBook() {
}

PhoneBook::PhoneBook(const QList<Contact> &) {
}

PhoneBook::PhoneBook(const PhoneBook &) {
}

bool PhoneBook::addContact(QString &FirstName, QString &LastName, QString &Surname, QString &email,
    QString &number) {
    if (FirstName.isEmpty() || LastName.isEmpty()
        || Surname.isEmpty() || email.isEmpty()
        || number.isEmpty()) {qDebug()<<"Ошибка создания контакта"<<Qt::endl;
        return false;
    }
    //Для необязательных поле  будет автоматически заполняться дефолтными значениями
    Contact newContact(FirstName, LastName, Surname, email, number, 1901, 1, 1 );
    contacts.push_back(newContact);
    qDebug()<<"Новый контакт создан успешно"<<Qt::endl;
    return true;
}

bool PhoneBook::removeContact(int &ind) {
    for (auto contact = contacts.begin(); contact != contacts.end(); ++contact) {
        if (contact->getIndex() == ind) {
            // Удаляем контакт из вектора
            contacts.erase(contact);
            qDebug()<<"Контакт удален"<<Qt::endl;
            return true;
        }
    }
    return false;
}


bool PhoneBook::editFirstName(int &index, QString &firstName ) {
    for (auto contact = contacts.begin(); contact != contacts.end(); ++contact) {//первый вариант цикла for(возможно более безопасный)
        if (contact->getIndex() == index) {
            contact->setFirstName(firstName);
            qDebug()<<"Имя успешно изменено"<<Qt::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::editLastName(int &index, QString &lastName) {
    for (Contact contact : contacts) {//второй вариант цикла for
        if (contact.getIndex() == index) {
            contact.setLastName(lastName);
            qDebug()<<"Фамилия успешна изменена"<<Qt::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::editSurname(int &index, QString &surname) {
    for (Contact contact : contacts) {
        if (contact.getIndex() == index) {
            contact.setSurname(surname);
            qDebug()<<"Отчество успешно изменено"<<Qt::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::editEmail(int &index, QString &email) {
    for (Contact contact : contacts) {
        if (contact.getIndex() == index) {
            contact.setEmail(email);
            qDebug()<<"Почта успешна изменена"<<Qt::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::editNumber(int &index, QString &number ) {
    for (Contact contact : contacts) {
        if (contact.getIndex() == index) {
            contact.addNumber(number);
            qDebug()<<"Номер успешно добавлен"<<Qt::endl;
            return true;
        }
    }
    return false;
}
bool PhoneBook::editBirthDate(int &index, BirthDate &date) {
    for (Contact contact : contacts) {
        if (contact.getIndex() == index) {
            contact.setBirthDate(date);
            qDebug()<<"Дата рождения успешно изменена"<<Qt::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::SaveInFile(const QString &fileName) {
     QFile file(fileName);

     if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
             return false;
         }
    QTextStream out(&file);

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

