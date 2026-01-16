//
// Created by Леонид Большаков on 27/10/25.
//

#include "Contact.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QString>
#include <QList>



Contact::Contact(): m_birthDate() {
    m_FirstName = " ";
    m_LastName = " ";
    m_Surname = " ";
    m_email = " ";
    m_number = {" "};
    m_Index = 0;
}

Contact::Contact(QString &FirstName, QString &LastName,
                 QString &Surname, QString &email, QList <QString> &numbers,
                 BirthDate &birthDate) {
    if (ValidationName(FirstName)) {
        m_FirstName = FirstName;
    }
    if (ValidationName(LastName)) {
        m_LastName = LastName;
    }
    if (ValidationName(Surname)) {
        m_Surname = Surname;
    }
    if (ValidationEmail(email)) {
        m_email = email;
    }
    for (QString num : numbers){
        if (ValidationNumber(num)) {
        m_number.push_back(num);
        }
    }

    m_birthDate = birthDate;
    m_Index = 0;
}

Contact::Contact(int id, QString &FirstName, QString &LastName,
                 QString &Surname, QString &email, QList <QString> &numbers,
                 BirthDate &birthDate) {
    m_Index = id;

    if (ValidationName(FirstName)) {
        m_FirstName = FirstName;
    }
    if (ValidationName(LastName)) {
        m_LastName = LastName;
    }
    if (ValidationName(Surname)) {
        m_Surname = Surname;
    }
    if (ValidationEmail(email)) {
        m_email = email;
    }
    for (QString num : numbers){
        if (ValidationNumber(num)) {
        m_number.push_back(num);
        }
    }

    m_birthDate = birthDate;
}

            //Сеттеры Contact
void Contact::setFirstName(QString &firstName) {
    if (ValidationName(firstName)) {
        m_FirstName = firstName;
    }
}

void Contact::setLastName(QString &lastName) {
    if (ValidationName(lastName)) {
        m_LastName = lastName;
    }
}

void Contact::setSurname(QString &surname) {
    if (ValidationName(surname)) {
        m_Surname = surname;
    }
}

void Contact::setEmail(QString &email) {
    if (ValidationEmail(email)) {
        m_email = email;
    }
}

void Contact::setNumber(QString &number) {
    if (ValidationNumber(number)) {
        m_number[0] = number;
    }

}

void Contact::setBirthDate( BirthDate &date) {
        m_birthDate = date;
}


            //Геттеры
QString Contact::getFirstName() const {
    return m_FirstName;
}

QString Contact::getLastName() const {
    return m_LastName;
}

QString Contact::getSurname() const {
    return m_Surname;
}

QString Contact::getEmail() const {
    return m_email;
}

QList<QString> Contact::getNumber() const {
    return m_number;
}

BirthDate Contact::getBirthDate() const {
    return m_birthDate;
}

        //Методы
//Валидация данных
bool Contact::ValidationName(QString &str) {
    // корректный ввод
    if (str[0] != '-' && str.back() != '-' && !str.isEmpty() && str[0] != ' ' && str.back() != ' ')  {
        return true;
    }
    // если есть пробелы
    if (str[0] == ' ' || str.back() == ' ') {
        // удаляем пробелы в начале
        while (str[0] == ' ') { str.remove(0, 1); }
        // удаляем пробелы в конце
        while (str.back() == ' ') {str.chop(1);}
        //опять проверяем на дефисы
        if (str[0] == '-' || str.back() == '-') {
            qDebug() << "Некорректный ввод" << Qt::endl;
            return false;
        }
        return true;
    }
    //проверка на дефисы
    if (str[0] == '-' || str.back() == '-') {
       qDebug() << "Некорректный ввод" << Qt::endl;
        return false;
    }
    return false;
}

bool Contact::ValidationEmail(QString &email) {
    bool haveAt = false;
    for (int i = 0; i < email.length(); i++ ) {
        if (email[i] == '@') {
            if (i == 0) return false; // @ в начале
            if (i == email.length() - 1) return false; // @ в конце
            haveAt = true;
        }
        if (email[i] == ' ' ) {email = email.remove(i,1);}
    }
    for (QChar c : email) {
        if (!c.isLetter() && !c.isDigit() && c != '@' && c != '.') {
            return false;
        }
    }
    if (haveAt == false){return false;}

    return true;

}

bool Contact::ValidationNumber(QString &number) {
    bool i = 1;
    for (QChar c : number) {
        if ( !c.isDigit() && c != '+' && c != '(' && c != ')' && c != '-') {
            i *= 0;
        }
    }
    int count = 0;
    for (QChar c : number) {
        if (c.isDigit()){ count += 1;}
    }
    if (count < 10){i *= 0;}
    return i;

}
bool Contact::addNumber(QString &number) {
    if (ValidationNumber(number)) {
        m_number.push_back(number);
        qDebug()<<"Номер успешно добавлен"<<Qt::endl;
        return true;
    }
    qDebug()<<"Некорректный номер"<<Qt::endl;
    return false;
}

bool Contact::removeNumber(int index)
{
    if (index >= 0 && index < m_number.size()) {
        m_number.removeAt(index);
        qDebug() << "Номер успешно удален" << Qt::endl;
        return true;
    }
    qDebug() << "Ошибка: неверный индекс для удаления номера" << Qt::endl;
    return false;
}

bool Contact::removeNumber(const QString& number)
{
    int index = m_number.indexOf(number);
    if (index != -1) {
        return removeNumber(index);
    }
    qDebug() << "Ошибка: номер не найден" << Qt::endl;
    return false;
}

int Contact::getIndex() const {
    return this->m_Index;
}











