//
// Created by Леонид Большаков on 27/10/25.
//

#include "Contact.h"
#include <iostream>
#include <string>
#include <vector>

int Contact::index = 0;

Contact::Contact(): birthDate() {
    m_FirstName = " ";
    m_LastName = " ";
    m_Surname = " ";
    m_email = " ";
    m_number = {" "};
}

Contact::Contact(std::string &FirstName, std::string &LastName,
                 std::string &Surname, std::string &email, std::string &number,
                 const int year, const int month, const int day): birthDate(year, month, day) {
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
    if (ValidationNumber(number)) {
        m_number = {number};
    }
    birthDate = BirthDate(year, month, day);
    index += 1;
}

            //Сеттеры Contact
void Contact::setFirstName(std::string &firstName) {
    if (ValidationName(firstName)) {
        m_FirstName = firstName;
    }
}

void Contact::setLastName(std::string &lastName) {
    if (ValidationName(lastName)) {
        m_LastName = lastName;
    }
}

void Contact::setSurname(std::string &surname) {
    if (ValidationName(surname)) {
        m_Surname = surname;
    }
}

void Contact::setEmail(std::string &email) {
    if (ValidationEmail(email)) {
        m_email = email;
    }
}

void Contact::setNumber(std::string &number) {
    if (ValidationNumber(number)) {
        m_number.push_back(number);
    }

}

void Contact::setBirthDate( BirthDate &date) {
        birthDate = date;
}


//Геттеры
std::string Contact::getFirstName() const {
    return m_FirstName;
}

std::string Contact::getLastName() const {
    return m_LastName;
}

std::string Contact::getSurname() const {
    return m_Surname;
}

std::string Contact::getEmail() const {
    return m_email;
}

std::vector<std::string> Contact::getNumber() const {
    return m_number;
}

BirthDate Contact::getBirthDate() const {
    return birthDate;
}

//Методы
//Валидация данных
bool Contact::ValidationName(std::string &str) {
    // корректный ввод
    if (str[0] != '-' && str.back() != '-' && !str.empty() && str[0] != ' ' && str.back() != ' ')  {
        return true;
    }
    // если есть пробелы
    if (str[0] == ' ' || str.back() == ' ') {
        // удаляем пробелы в начале
        while (str[0] == ' ') { str.erase(0, 1); }
        // удаляем пробелы в конце
        while (str.back() == ' ') {str.pop_back();}
        //опять проверяем на дефисы
        if (str[0] == '-' || str.back() == '-') {
            std::cout << "Некорректный ввод" << std::endl;
            return false;
        }
        return true;
    }
    //проверка на дефисы
    if (str[0] == '-' || str.back() == '-') {
        std::cout << "Некорректный ввод" << std::endl;
        return false;
    }
    return false;
}

bool Contact::ValidationEmail(std::string &email) {
    bool haveAt = false;
    for (int i = 0; i < email.length(); i++ ) {
        if (email[i] == '@') {
            if (i == 0) return false; // @ в начале
            if (i == email.length() - 1) return false; // @ в конце
            haveAt = true;
        }
        if (email[i] == ' ' ) {email = email.erase(i,1);}
    }
    for (char c : email) {
        if (!isalpha(c) && !isdigit(c) && c != '@' && c != '.') {
            return false;
        }
    }
    if (haveAt == false){return false;}

    return true;

}

bool Contact::ValidationNumber(std::string &number) {
    bool i = 1;
    for (char c : number) {
        if ( !isdigit(c) && c != '+' && c != '(' && c != ')' && c != '-') {
            i *= 0;
        }
    }
    int count = 0;
    for (char c : number) {
        if (isdigit(c)){ count += 1;}
    }
    if (count < 10){i *= 0;}
    return i;

}
bool Contact::addNumber(std::string &number) {
    if (ValidationNumber(number)) {
        m_number.push_back(number);
        std::cout<<"Номер успешно добавлен"<<std::endl;
        return true;
    }
    std::cout<<"Некорректный номер"<<std::endl;
    return false;
}

int Contact::getIndex() const {
    return this->index;
}











