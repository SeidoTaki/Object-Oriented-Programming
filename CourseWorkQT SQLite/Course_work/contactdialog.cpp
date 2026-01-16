#include "contactdialog.h"
#include <QInputDialog>


ContactDialog::ContactDialog(QWidget *parent)
    : QDialog(parent),  extraPhonesLayout(nullptr), isEditMode(false), tempContactForNewMode(nullptr), currentContact(nullptr)
{
    setupNewMode();
    setWindowTitle("Добавить контакт");
    resize(1000, 600);
}

ContactDialog::ContactDialog(Contact& contact, QWidget *parent)
    : QDialog(parent),  extraPhonesLayout(nullptr), isEditMode(true), tempContactForNewMode(nullptr), currentContact(&contact)
{
    setupNewMode();
    setupEditMode(contact);
    setWindowTitle("Редактировать контакт");
    resize(1000, 600);
}

ContactDialog::~ContactDialog()
{
    // Удаляем временный контакт, созданный для нового режима
    if (!isEditMode && tempContactForNewMode) {
        delete tempContactForNewMode;
    }
}

void ContactDialog::setupNewMode()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    formLayout = new QFormLayout();

    // Создаем поля ввода
    editFirstName = new QLineEdit(this);
    editLastName = new QLineEdit(this);
    editSurname = new QLineEdit(this);
    editEmail = new QLineEdit(this);
    editPhone = new QLineEdit(this);
    editBirthDate = new QLineEdit(this);
    editBirthMonth = new QLineEdit(this);
    editBirthYear = new QLineEdit(this);

    // Добавляем подсказки
    editFirstName->setPlaceholderText("Введите имя (только буквы)");
    editLastName->setPlaceholderText("Введите фамилию (только буквы)");
    editSurname->setPlaceholderText("Введите отчество (только буквы)");
    editEmail->setPlaceholderText("example@mail.ru");
    editPhone->setPlaceholderText("+7(XXX)XXX-XX-XX или 8XXXXXXXXXX");
    editBirthDate->setPlaceholderText("Введите день месяца цифрами");
    editBirthMonth->setPlaceholderText("Введите месяца цифрами");
    editBirthYear->setPlaceholderText("Введите год цифрами");


    // Добавляем поля в форму
    formLayout->addRow("Имя*:", editFirstName);
    formLayout->addRow("Фамилия*:", editLastName);
    formLayout->addRow("Отчество*:", editSurname);
    formLayout->addRow("День рождения*:", editBirthDate);
    formLayout->addRow("Месяц рождения*:", editBirthMonth);
    formLayout->addRow("Год рождения*:", editBirthYear);
    formLayout->addRow("Email*:", editEmail);
    formLayout->addRow("Телефон*:", editPhone);

    // Создаем layout для дополнительных телефонов
    extraPhonesLayout = new QVBoxLayout();

    // Кнопка для добавления нового номера
    btnAddPhone = new QPushButton("+ Добавить номер", this);
    connect(btnAddPhone, &QPushButton::clicked, this, &ContactDialog::onAddPhoneClicked);
    extraPhonesLayout->addWidget(btnAddPhone);

    // Добавляем секцию для дополнительных телефонов в форму
    formLayout->addRow("Доп. телефоны:", extraPhonesLayout);

    mainLayout->addLayout(formLayout);

    // Добавляем подсказку
    QLabel *hintLabel = new QLabel("* - обязательные поля\n"
                                   "Имя, Фамилия, Отчество: только буквы, без дефисов в начале/конце\n"
                                   "Email: должен содержать @ и быть корректным\n"
                                   "Телефон: минимум 10 цифр\n"
                                   "Для добавления дополнительных телефонов используйте кнопку \"+ Добавить номер\"", this);
    hintLabel->setWordWrap(true);
    QFont hintFont = hintLabel->font();
    hintFont.setPointSize(9);
    hintLabel->setFont(hintFont);
    mainLayout->addWidget(hintLabel);

    // Кнопки
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    btnOk = new QPushButton("Добавить", this);
    btnCancel = new QPushButton("Отмена", this);

    btnOk->setDefault(true);

    buttonLayout->addStretch();
    buttonLayout->addWidget(btnOk);
    buttonLayout->addWidget(btnCancel);

    mainLayout->addLayout(buttonLayout);

    // Подключаем сигналы
    connect(btnOk, &QPushButton::clicked, this, &ContactDialog::onOkClicked);
    connect(btnCancel, &QPushButton::clicked, this, &ContactDialog::onCancelClicked);
}

void ContactDialog::setupEditMode(const Contact& contact)
{
    // Заполняем поля данными из контакта
    editFirstName->setText(contact.getFirstName());
    editLastName->setText(contact.getLastName());
    editSurname->setText(contact.getSurname());
    editEmail->setText(contact.getEmail());
    editBirthDate->setText(QString::number(contact.m_birthDate.getDay()));
    editBirthMonth->setText(QString::number(contact.m_birthDate.getMonth()));
    editBirthYear->setText(QString::number(contact.m_birthDate.getYear()));

    // Получаем все телефоны
    QList<QString> numbers = contact.getNumber();

    if (!numbers.isEmpty()) {
        editPhone->setText(numbers.first());
    }

    if (extraPhonesLayout) {
        QLayoutItem* item;
        while ((item = extraPhonesLayout->takeAt(0)) != nullptr) {
            if (item->widget() && item->widget() != btnAddPhone) {
                item->widget()->deleteLater();
            } else if (item->layout()) {
                // Удаляем вложенный layout
                QLayout* layout = item->layout();
                while (QLayoutItem* child = layout->takeAt(0)) {
                    if (child->widget()) {
                        child->widget()->deleteLater();
                    }
                    delete child;
                }
                delete layout;
            }
            delete item;
        }

    }

    // Отображаем дополнительные номера (начиная со второго)
    for (int i = 1; i < numbers.size(); ++i) {
        addPhoneToDisplay(numbers[i]);
    }
    // Кнопка для добавления нового номера
    if (extraPhonesLayout && btnAddPhone) {
        extraPhonesLayout->addWidget(btnAddPhone);
    }

    // Обновляем текст кнопки сохранения
    btnOk->setText("Сохранить");
}

// Метод для получения контакта
Contact& ContactDialog::getContact() {
    if (isEditMode && currentContact) {
        return *currentContact;
    } else if (!isEditMode && tempContactForNewMode) {
        return *tempContactForNewMode;
    } else {
        // Создаем временный контакт, если нужно
        static Contact defaultContact;
        return defaultContact;
    }
}

// Методы для получения данных
QString ContactDialog::getFirstName() const {
    return editFirstName->text().trimmed();
}

QString ContactDialog::getLastName() const {
    return editLastName->text().trimmed();
}

QString ContactDialog::getSurname() const {
    return editSurname->text().trimmed();
}

QString ContactDialog::getBirthDate() const {
    return editBirthDate->text().trimmed();
}

QString ContactDialog::getBirthMonth() const {
    return editBirthMonth->text().trimmed();
}
QString ContactDialog::getBirthYear() const {
    return editBirthYear->text().trimmed();
}

QString ContactDialog::getEmail() const {
    return editEmail->text().trimmed();
}

QString ContactDialog::getPhoneNumber() const {
    return editPhone->text().trimmed();
}



void ContactDialog::onOkClicked()
{
    if (validateInput()) {
        accept();
    }
}

void ContactDialog::onCancelClicked()
{
    reject();
}

void ContactDialog::onAddPhoneClicked()
{
       QString newPhone = QInputDialog::getText(this,
                                                "Добавить номер",
                                                "Введите новый номер телефона:",
                                                QLineEdit::Normal,
                                                "");
       if (!newPhone.isEmpty()) {
           // Валидируем номер
           Contact tempContact;
           QString phoneCopy = newPhone;

           if (tempContact.ValidationNumber(phoneCopy)) {
            // Создаем временный контакт, если его нет
            if (!isEditMode && !tempContactForNewMode) {
                tempContactForNewMode = new Contact();
            }

            // Добавляем номер в контакт
            bool added = false;
            if (isEditMode && currentContact) {
                added = currentContact->addNumber(phoneCopy);
            } else if (!isEditMode && tempContactForNewMode) {
                added = tempContactForNewMode->addNumber(phoneCopy);
            }

            if (added) {               
                addPhoneToDisplay(phoneCopy);

                QMessageBox::information(this, "Успех",
                    "Номер успешно добавлен к контакту");
            } else {
                QMessageBox::warning(this, "Ошибка",
                    "Не удалось добавить номер. Проверьте правильность ввода.");
            }
        } else {
            QMessageBox::warning(this, "Ошибка",
                "Некорректный номер телефона. Должен содержать минимум 10 цифр.");
        }
    }
}
void ContactDialog::addPhoneToDisplay(const QString& phoneNumber)
{
    if (!extraPhonesLayout) return;

    // Создаем горизонтальный layout для одного номера
    QHBoxLayout *phoneRowLayout = new QHBoxLayout();

    // Добавляем метку с номером
    QLabel *phoneLabel = new QLabel(phoneNumber, this);
    phoneRowLayout->addWidget(phoneLabel);
    phoneRowLayout->addStretch();

    // Добавляем кнопку удаления
    QPushButton *btnDelete = new QPushButton("×", this);
    btnDelete->setFixedSize(25, 25);
    btnDelete->setToolTip("Удалить этот номер");

    // Сохраняем номер в свойстве кнопки для удаления
    btnDelete->setProperty("phoneNumber", phoneNumber);

    connect(btnDelete, &QPushButton::clicked, this, &ContactDialog::onDeletePhoneClicked);

    phoneRowLayout->addWidget(btnDelete);

    // Вставляем перед кнопкой "Добавить номер"
    int insertIndex = extraPhonesLayout->count() - 1;
    extraPhonesLayout->insertLayout(insertIndex, phoneRowLayout);
}

void ContactDialog::onDeletePhoneClicked()
{
    QPushButton *senderButton = qobject_cast<QPushButton*>(sender());
    if (!senderButton) return;

    QString phoneToDelete = senderButton->property("phoneNumber").toString();

    // Удаляем номер из контакта
    bool removed = false;

    if (isEditMode && currentContact) {
        removed = currentContact->removeNumber(phoneToDelete);
    } else if (!isEditMode && tempContactForNewMode) {
        removed = tempContactForNewMode->removeNumber(phoneToDelete);
    }

    if (removed) {
        // Находим кнопку удаления в иерархии виджетов
        QWidget *parentWidget = senderButton->parentWidget();
        if (parentWidget) {
            // Ищем индекс layout'а, содержащего эту кнопку
            int index = -1;
            for (int i = 0; i < extraPhonesLayout->count(); ++i) {
                QLayoutItem *item = extraPhonesLayout->itemAt(i);
                if (item && item->layout()) {
                    // Проверяем, содержит ли этот layout нашу кнопку
                    for (int j = 0; j < item->layout()->count(); ++j) {
                        QLayoutItem *childItem = item->layout()->itemAt(j);
                        if (childItem && childItem->widget() == senderButton) {
                            index = i;
                            break;
                        }
                    }
                    if (index != -1) break;
                }
            }

            if (index != -1) {
                // Удаляем layout и все его виджеты
                QLayoutItem *item = extraPhonesLayout->takeAt(index);
                if (item) {
                    // Удаляем все виджеты из layout
                    QLayout *layout = item->layout();
                    if (layout) {
                        while (QLayoutItem *child = layout->takeAt(0)) {
                            if (child->widget()) {
                                child->widget()->deleteLater();
                            }
                            delete child;
                        }
                    }
                    delete item;
                }

                QMessageBox::information(this, "Успех",
                    QString("Номер %1 удален").arg(phoneToDelete));
            }
        }
    } else {
        QMessageBox::warning(this, "Ошибка",
            "Не удалось удалить номер");
    }
}

bool ContactDialog::validateInput()
{
    // Создаем временный объект Contact для использования его методов валидации
        Contact tempContact;
    // Получаем данные из полей
        QString firstName = editFirstName->text().trimmed();
        QString lastName = editLastName->text().trimmed();
        QString surname = editSurname->text().trimmed();
        QString email = editEmail->text().trimmed();
        QString phone = editPhone->text().trimmed();
        QString birthDateStr = editBirthDate->text().trimmed();
        QString birthMonthStr = editBirthMonth->text().trimmed();
        QString birthYearStr = editBirthYear->text().trimmed();

        // Проверка на пустые поля
        if (firstName.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Имя не может быть пустым");
            editFirstName->setFocus();
            return false;
        }

        if (lastName.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Фамилия не может быть пустой");
            editLastName->setFocus();
            return false;
        }

        if (surname.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Отчество не может быть пустым");
            editSurname->setFocus();
            return false;
        }

        if (email.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Email не может быть пустым");
            editEmail->setFocus();
            return false;
        }

        if (phone.isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Телефон не может быть пустым");
            editPhone->setFocus();
            return false;
        }

        // Используем методы валидации из класса Contact

        int day = birthDateStr.toInt();
        int month = birthMonthStr.toInt();
        int year = birthYearStr.toInt();

        if (year < 1900 || year > 2025) {
            QMessageBox::warning(this, "Ошибка",
                QString("Некорректный год рождения: %1\nГод должен быть в диапазоне 1900-2025").arg(year));
            editBirthYear->setFocus();
            editBirthYear->selectAll();
            return false;
        }

        if (month < 1 || month > 12) {
            QMessageBox::warning(this, "Ошибка",
                QString("Некорректный месяц рождения: %1\nМесяц должен быть в диапазоне 1-12").arg(month));
            editBirthMonth->setFocus();
            editBirthMonth->selectAll();
            return false;
        }

        // Проверка дней в месяце
        int maxDays = daysInMonth(month, year);
        if (day < 1 || day > maxDays) {
            QMessageBox::warning(this, "Ошибка",
                QString("Некорректный день рождения: %1\nДля %2.%3 допустимый диапазон: 1-%4")
                    .arg(day).arg(month).arg(year).arg(maxDays));
            editBirthDate->setFocus();
            editBirthDate->selectAll();
            return false;
        }
        BirthDate tempBirthDate(year, month, day);

        QString firstNameCopy = firstName;
        QString lastNameCopy = lastName;
        QString surnameCopy = surname;
        QString emailCopy = email;
        QString phoneCopy = phone;

        // Валидация имени
        if (!tempContact.ValidationName(firstNameCopy)) {
            QMessageBox::warning(this, "Ошибка",
                "Некорректное имя:\n"
                "- Не должно начинаться или заканчиваться дефисом\n"
                "- Не должно начинаться или заканчиваться пробелом");
            editFirstName->setFocus();
            editFirstName->selectAll();
            return false;
        }

        // Валидация фамилии
        if (!tempContact.ValidationName(lastNameCopy)) {
            QMessageBox::warning(this, "Ошибка",
                "Некорректная фамилия:\n"
                "- Не должна начинаться или заканчиваться дефисом\n"
                "- Не должна начинаться или заканчиваться пробелом");
            editLastName->setFocus();
            editLastName->selectAll();
            return false;
        }

        // Валидация отчества
        if (!tempContact.ValidationName(surnameCopy)) {
            QMessageBox::warning(this, "Ошибка",
                "Некорректное отчество:\n"
                "- Не должно начинаться или заканчиваться дефисом\n"
                "- Не должно начинаться или заканчиваться пробелом");
            editSurname->setFocus();
            editSurname->selectAll();
            return false;
        }

        // Валидация email
        if (!tempContact.ValidationEmail(emailCopy)) {
            QMessageBox::warning(this, "Ошибка",
                "Некорректный email:\n"
                "- Должен содержать символ @\n"
                "- @ не может быть в начале или конце\n"
                "- Может содержать только буквы, цифры, @ и точку");
            editEmail->setFocus();
            editEmail->selectAll();
            return false;
        }

        // Валидация телефона
        if (!tempContact.ValidationNumber(phoneCopy)) {
            QMessageBox::warning(this, "Ошибка",
                "Некорректный номер телефона:\n"
                "- Должен содержать минимум 10 цифр\n"
                "- Может содержать только цифры, +, (, ), -\n"
                "- Примеры: +7(999)123-45-67, 89991234567");
            editPhone->setFocus();
            editPhone->selectAll();
            return false;
        }


        // Дополнительная проверка: телефон должен содержать достаточно цифр
        int digitCount = 0;
        for (QChar c : phoneCopy) {
            if (c.isDigit()) {
                digitCount++;
            }
        }

        if (digitCount < 10) {
            QMessageBox::warning(this, "Ошибка",
                QString("Номер телефона должен содержать минимум 10 цифр.\n"
                       "Введено цифр: %1").arg(digitCount));
            editPhone->setFocus();
            editPhone->selectAll();
            return false;
        }

        // Все проверки пройдены
        // Обновляем поля с очищенными значениями (если валидация что-то исправила)
        if (firstName != firstNameCopy) {
            editFirstName->setText(firstNameCopy);
        }
        if (lastName != lastNameCopy) {
            editLastName->setText(lastNameCopy);
        }
        if (surname != surnameCopy) {
            editSurname->setText(surnameCopy);
        }
        if (email != emailCopy) {
            editEmail->setText(emailCopy);
        }


        if (!isEditMode) {
            if (!tempContactForNewMode) {
                tempContactForNewMode = new Contact();
            }

            // Устанавливаем данные в временный контакт
            tempContactForNewMode->setFirstName(firstNameCopy);
            tempContactForNewMode->setLastName(lastNameCopy);
            tempContactForNewMode->setSurname(surnameCopy);
            tempContactForNewMode->setEmail(emailCopy);
            tempContactForNewMode->setNumber(phoneCopy);
            tempContactForNewMode->setBirthDate(tempBirthDate);

            // Очищаем старые номера (кроме основного)
            QList<QString> numbers = tempContactForNewMode->getNumber();
            while (numbers.size() > 1) {
                tempContactForNewMode->removeNumber(1);
                numbers = tempContactForNewMode->getNumber();
            }


        }

        return true;
    }
