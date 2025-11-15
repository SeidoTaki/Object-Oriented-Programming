//
// Created by Леонид Большаков on 28/10/25.
//

#include "PhoneBook.h"

PhoneBook::PhoneBook() {
}

PhoneBook::PhoneBook(const std::vector<Contact> &) {
}

PhoneBook::PhoneBook(const PhoneBook &) {
}

bool PhoneBook::addContact(std::string &FirstName, std::string &LastName, std::string &Surname, std::string &email,
    std::string &number) {
    if (FirstName.empty() || LastName.empty()
        || Surname.empty() || email.empty()
        || number.empty()) {std::cout<<"Ошибка создания контакта"<<std::endl;
        return false;
    }
    //Для необязательных поле  будет автоматически заполняться дефолтными значениями
    Contact newContact(FirstName, LastName, Surname, email, number, 1901, 1, 1 );
    contacts.push_back(newContact);
    std::cout<<"Новый контакт создан успешно"<<std::endl;
    return true;
}

bool PhoneBook::removeContact(int &ind) {
    for (auto contact = contacts.begin(); contact != contacts.end(); ++contact) {
        if (contact->getIndex() == ind) {
            // Удаляем контакт из вектора
            contacts.erase(contact);
            std::cout<<"Контакт удален"<<std::endl;
            return true;
        }
    }
    return false;
}


bool PhoneBook::editFirstName(int &index, std::string &firstName ) {
    for (auto contact = contacts.begin(); contact != contacts.end(); ++contact) {//первый вариант цикла for(возможно более безопасный)
        if (contact->getIndex() == index) {
            contact->setFirstName(firstName);
            std::cout<<"Имя успешно изменено"<<std::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::editLastName(int &index, std::string &lastName) {
    for (Contact contact : contacts) {//второй вариант цикла for
        if (contact.getIndex() == index) {
            contact.setLastName(lastName);
            std::cout<<"Фамилия успешна изменена"<<std::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::editSurname(int &index, std::string &surname) {
    for (Contact contact : contacts) {
        if (contact.getIndex() == index) {
            contact.setSurname(surname);
            std::cout<<"Отчество успешно изменено"<<std::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::editEmail(int &index, std::string &email) {
    for (Contact contact : contacts) {
        if (contact.getIndex() == index) {
            contact.setEmail(email);
            std::cout<<"Почта успешна изменена"<<std::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::editNumber(int &index, std::string &number, int &i ) {
    for (Contact contact : contacts) {
        if (contact.getIndex() == index) {
            contact.addNumber(number);
            std::cout<<"Номер успешно добавлен"<<std::endl;
            return true;
        }
    }
    return false;
}
bool PhoneBook::editBirthDate(int &index, BirthDate &date) {
    for (Contact contact : contacts) {
        if (contact.getIndex() == index) {
            contact.setBirthDate(date);
            std::cout<<"Дата рождения успешно изменена"<<std::endl;
            return true;
        }
    }
    return false;
}

bool PhoneBook::SaveInFile(const std::string &fileName) {
    std::ofstream file(fileName);
    if (!file.is_open()) {
        return false;
    }
    for (Contact contact : contacts) {
        std::string Line;
        Line += "|| " + std::to_string(contact.getIndex()) + " | ";
        Line += contact.getFirstName() + " | ";
        Line += contact.getLastName() + " | ";
        Line += contact.getSurname() + " | ";
        Line += contact.getEmail() + " | ";
        BirthDate birth_date = contact.getBirthDate();
        Line += std::to_string(birth_date.getDay()) + "." + std::to_string(birth_date.getMonth()) + "." + std::to_string(birth_date.getYear()) + " | ";
        std::vector<std::string> numbers = contact.getNumber();
        std::string numbersStr;
        for (int i = 0; i < numbers.size(); ++i) {
            numbersStr += numbers[i];
            if (i < numbers.size() - 1) {
                numbersStr += ", ";
            }
        }
        Line += numbersStr + " ||" ;
        file << Line << std::endl;
    }
    std::cout << "Данные успешно сохранены в файл" << std::endl;
    file.close();
    return true;
}
