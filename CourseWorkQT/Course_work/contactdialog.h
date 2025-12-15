#ifndef ContactDialog_H
#define ContactDialog_H
#include <QLabel>
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>

#include "Contact.h"
class ContactDialog : public QDialog
{
    Q_OBJECT

public:
    // Конструктор для добавления нового контакта
    explicit ContactDialog(QWidget *parent = nullptr);
    // Конструктор для редактирования существующего контакта
    ContactDialog(Contact& contact, QWidget *parent = nullptr);
    // Деструктор
     ~ContactDialog();
    // Методы для получения данных
    QString getFirstName() const;
    QString getLastName() const;
    QString getSurname() const;
    QString getBirthDate() const;
    QString getBirthMonth() const;
    QString getBirthYear() const;
    QString getEmail() const;
    QString getPhoneNumber() const;


    Contact& getContact();

private slots:
    void onOkClicked();
    void onCancelClicked();
    void onAddPhoneClicked();
private:

    bool validateInput();
    void setupNewMode();
    void setupEditMode(const Contact& contact);

    // Поля ввода
    QLineEdit *editFirstName;
    QLineEdit *editLastName;
    QLineEdit *editSurname;
    QLineEdit *editEmail;
    QLineEdit *editPhone;
    QLineEdit *editBirthDate;
    QLineEdit *editBirthMonth;
    QLineEdit *editBirthYear;

    QFormLayout *formLayout;
    QVBoxLayout *extraPhonesLayout;
    QList<QLineEdit*> phoneNumberEdits;  // Список всех полей ввода номеров

    void addPhoneToDisplay(const QString& phoneNumber);
    void onDeletePhoneClicked();

    QPushButton *btnOk;
    QPushButton *btnCancel;
    QPushButton *btnAddPhone;  // Кнопка "Добавить номер"

    bool isEditMode;
    Contact* tempContactForNewMode;
    Contact* currentContact;  // Указатель на редактируемый контакт


};

#endif // ContactDialog_H
