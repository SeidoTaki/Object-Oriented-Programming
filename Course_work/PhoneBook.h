
#ifndef PHONEBOOK_H
#define PHONEBOOK_H
#include "Contact.h"
#include <iostream>
#include <fstream>
class PhoneBook {
    std::vector <Contact> contacts;
    public:
    PhoneBook();
    PhoneBook(const std::vector <Contact> &);
    PhoneBook(const PhoneBook &);
            //Методы
    bool addContact(std::string &FirstName, std::string &LastName,
        std::string &Surname, std::string &email,
        std::string &number);
    bool removeContact(int &ind);

    bool editFirstName(int &index, std::string &);
    bool editLastName(int &index, std::string &);
    bool editSurname(int &index, std::string &);
    bool editEmail(int &index, std::string &);
    bool editNumber(int &index, std::string &, int &i);
    bool editBirthDate(int &index, BirthDate &date);

    bool SaveInFile(const std::string& fileName);
};



#endif //PHONEBOOK_H
