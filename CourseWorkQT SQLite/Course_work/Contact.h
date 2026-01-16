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
    int m_Index;

    public:
    BirthDate m_birthDate;
    //Конструкторы
    Contact();
    Contact(QString &FirstName, QString &LastName,
        QString &Surname, QString &email,
        QList <QString> &number,  BirthDate &birthDate);
    Contact(int id, QString &FirstName, QString &LastName,
        QString &Surname, QString &email,
        QList <QString> &number, BirthDate &birthDate);
    //Сеттеры
    void setFirstName(QString &firstName);
    void setLastName(QString &lastName);
    void setSurname(QString &surname);
    void setEmail(QString &email);
    void setNumber(QString &number);
    void setBirthDate(BirthDate &date);
    void setId(int id) { m_Index = id; }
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
        m_Index = other.m_Index;
        m_birthDate = other.m_birthDate;
        m_number = other.m_number;
        return *this;
    }
    bool ValidationName(QString &str);
    bool ValidationEmail(QString &str);
    bool ValidationNumber(QString &str);
    bool addNumber(QString &number);
    bool removeNumber(int index);
    bool removeNumber(const QString& number);
    int getIndex() const;

};


#endif //CONTACT_H
