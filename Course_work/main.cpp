
#include "PhoneBook.h"
using namespace Qt;
int main() {
    qDebug() << "ТЕСТИРОВАНИЕ PHONEBOOK" << endl;

    // Создаем телефонную книгу
    PhoneBook phoneBook;

    // Тест 1: Добавление контакта
    qDebug() << "1.Тест добавления контакта:" << endl;
    QString firstName = "Леонид";
    QString lastName = "Большаков";
    QString surname = "Олегович";
    QString email = "bolshakov@mail.ru";
    QString number = "+7(123)456-7890";

    bool result = phoneBook.addContact(firstName, lastName, surname, email, number);
    qDebug() << "Результат добавления: " << (result ? "УСПЕХ" : "ОШИБКА") << endl;

    // Тест 2: Сохранение в файл
    qDebug() << "2.Тест сохранения в файл:" << endl;
    QString filename = "test_phonebook.txt";
    bool saveResult = phoneBook.SaveInFile(filename);
    qDebug() << "Результат сохранения: " << (saveResult ? "УСПЕХ" : "ОШИБКА") << endl;

    // Тест 3: Проверка BirthDate
    qDebug() << "3. Тест класса BirthDate:" << endl;
    BirthDate date(2000, 5, 15);
    qDebug() << "Дата: " << QString::number(date.getDay()) << "."
             << QString::number(date.getMonth()) << "."
             << QString::number(date.getYear()) << endl;

    // Тест 4: Проверка валидации
    qDebug() << "4. Тест валидации данных:" << endl;
    Contact contact;
    QString testName = "Петр";
    QString testEmail = "petr@mail.ru";
    QString testNumber = "89123456789";

    qDebug() << "Валидация имени: " << contact.ValidationName(testName) << endl;
    qDebug() << "Валидация email: " << contact.ValidationEmail(testEmail) << endl;
    qDebug() << "Валидация номера: " << contact.ValidationNumber(testNumber) << endl;

    qDebug() << "ТЕСТИРОВАНИЕ ЗАВЕРШЕНО" << endl;

    return 0;
}
