#include <iostream>
#include "PhoneBook.h"
using namespace std;
int main() {
    cout << "ТЕСТИРОВАНИЕ PHONEBOOK" << endl;

    // Создаем телефонную книгу
    PhoneBook phoneBook;

    // Тест 1: Добавление контакта
    cout << "1.Тест добавления контакта:" << endl;
    string firstName = "Леонид";
    string lastName = "Большаков";
    string surname = "Олегович";
    string email = "bolshakov@mail.ru";
    string number = "+7(123)456-7890";

    bool result = phoneBook.addContact(firstName, lastName, surname, email, number);
    cout << "Результат добавления: " << (result ? "УСПЕХ" : "ОШИБКА") << endl;

    // Тест 2: Сохранение в файл
    cout << "2.Тест сохранения в файл:" << endl;
    string filename = "test_phonebook.txt";
    bool saveResult = phoneBook.SaveInFile(filename);
    cout << "Результат сохранения: " << (saveResult ? "УСПЕХ" : "ОШИБКА") << endl;

    // Тест 3: Проверка BirthDate
    cout << "3. Тест класса BirthDate:" << endl;
    BirthDate date(2000, 5, 15);
    cout << "Дата: " << date.getDay() << "." << date.getMonth() << "." << date.getYear() << endl;

    // Тест 4: Проверка валидации
    cout << "4. Тест валидации данных:" << endl;
    Contact contact;
    string testName = "Петр";
    string testEmail = "petr@mail.ru";
    string testNumber = "89123456789";

    cout << "Валидация имени: " << contact.ValidationName(testName) << endl;
    cout << "Валидация email: " << contact.ValidationEmail(testEmail) << endl;
    cout << "Валидация номера: " << contact.ValidationNumber(testNumber) << endl;

    cout << "ТЕСТИРОВАНИЕ ЗАВЕРШЕНО" << endl;

    return 0;
}