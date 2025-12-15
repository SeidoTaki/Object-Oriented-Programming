//
// Created by Леонид Большаков on 27/10/25.
//

#ifndef CONTACT_H
#define CONTACT_H
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QString>
#include <QList>
#include "BirthDate.h"


class Contact {
    QString m_FirstName;
    QString m_LastName;
    QString m_Surname;
    QString m_email;
    QList <QString> m_number;
    static int index ;
    BirthDate birthDate;
    public:
    //Конструкторы
    Contact();
    Contact(QString &FirstName, QString &LastName,
        QString &Surname, QString &email,
        QString &number,  int year,  int month,  int day);
    //Сеттеры
    void setFirstName(QString &firstName);
    void setLastName(QString &lastName);
    void setSurname(QString &surname);
    void setEmail(QString &email);
    void setNumber(QString &number);
    void setBirthDate(BirthDate &date);
    //Геттеры
    QString getFirstName() const;
    QString getLastName() const;
    QString getSurname() const;
    QString getEmail() const;
    QList<QString> getNumber() const;
    BirthDate getBirthDate() const;

   //Методы
    Contact& operator=(const Contact& other) {
        m_FirstName = other.m_FirstName;
        m_LastName = other.m_LastName;
        m_Surname = other.m_Surname;
        m_email = other.m_email;
        index = other.index;
        birthDate = other.birthDate;
        m_number = other.m_number;
        return *this;
    }
    bool ValidationName(QString &str);
    bool ValidationEmail(QString &str);
    bool ValidationNumber(QString &str);
    bool addNumber(QString &number);
    int getIndex() const;
};


#endif //CONTACT_H
