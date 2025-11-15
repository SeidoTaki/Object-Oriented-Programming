//
// Created by Леонид Большаков on 27/10/25.
//

#ifndef CONTACT_H
#define CONTACT_H
#include <string>
#include <vector>
#include "BirthDate.h"


class Contact {
    std::string m_FirstName;
    std::string m_LastName;
    std::string m_Surname;
    std::string m_email;
    std::vector <std::string> m_number;
    static int index ;
    BirthDate birthDate;
    public:
    //Конструкторы
    Contact();
    Contact(std::string &FirstName, std::string &LastName,
        std::string &Surname, std::string &email,
        std::string &number,  int year,  int month,  int day);
    //Сеттеры
    void setFirstName(std::string &firstName);
    void setLastName(std::string &lastName);
    void setSurname(std::string &surname);
    void setEmail(std::string &email);
    void setNumber(std::string &number);
    void setBirthDate(BirthDate &date);
    //Геттеры
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getSurname() const;
    std::string getEmail() const;
    std::vector<std::string> getNumber() const;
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
    bool ValidationName(std::string &str);
    bool ValidationEmail(std::string &str);
    bool ValidationNumber(std::string &str);
    bool addNumber(std::string &number);
    int getIndex() const;
};


#endif //CONTACT_H
