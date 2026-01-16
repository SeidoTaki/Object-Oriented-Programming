#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "DbManager.h"
#include <QMessageBox>
#include <QFileDialog>

mainwindow::mainwindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::mainwindow)
{
    ui->setupUi(this);
    resize(1200, 800);

    // Настройка таблицы
    ui->tableContacts->setColumnCount(3);
    ui->tableContacts->setHorizontalHeaderLabels(QStringList() << "ФИО" << "Телефон" << "Email");
    ui->tableContacts->horizontalHeader()->setStretchLastSection(true);

    // Соединение сигналов и слотов
    connect(ui->btnAdd, &QPushButton::clicked, this, &mainwindow::on_btnAdd_clicked);
    connect(ui->btnEdit, &QPushButton::clicked, this, &mainwindow::on_btnEdit_clicked);
    connect(ui->btnDelete, &QPushButton::clicked, this, &mainwindow::on_btnDelete_clicked);
    connect(ui->btnSearch, &QPushButton::clicked, this, &mainwindow::on_btnSearch_clicked);
    connect(ui->comboSort, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &mainwindow::on_comboSort_currentIndexChanged);

    // Загружаем данные из БД если подключение есть
    if (DbManager::instance().isConnected()) {
        loadFromDatabase();
    } else {
        // Иначе добавляем тестовые данные
        addSampleData();
    }

    // Обновляем таблицу
    updateTable();


    // Обновляем статус бар
    ui->statusbar->showMessage("Готово. Контактов: " + QString::number(phoneBook.getContactCount()));
}

mainwindow::~mainwindow()
{
    delete ui;
}

void mainwindow::loadFromDatabase()
{
    if (DbManager::instance().isConnected()) {
        QList<Contact> contacts = DbManager::instance().loadAllContacts();
        for (const Contact& contact : contacts) {
            // Добавляем контакт в phoneBook
            QString firstName = contact.getFirstName();
            QString lastName = contact.getLastName();
            QString surname = contact.getSurname();
            QString email = contact.getEmail();
            QList<QString> numbers = contact.getNumber();
            BirthDate birthDate = contact.getBirthDate();

            phoneBook.addContact(firstName, lastName, surname, email, numbers, birthDate);
        }
        ui->statusbar->showMessage("Данные загружены из базы данных", 3000);
    }
}

void mainwindow::on_btnAdd_clicked(){
    ContactDialog dialog(this);

    if (dialog.exec() == QDialog::Accepted) {
        // Получаем данные из диалога
        QString firstName = dialog.getFirstName();
        QString lastName = dialog.getLastName();
        QString surname = dialog.getSurname();
        QString birthDate = dialog.getBirthDate();
        QString birthMonth = dialog.getBirthMonth();
        QString birthYear = dialog.getBirthYear();
        QString email = dialog.getEmail();
        QString phone = dialog.getPhoneNumber();

        // Получаем ВСЕ номера из диалога (основной + дополнительные)
        Contact& contactFromDialog = dialog.getContact();
        QList<QString> allNumbers = contactFromDialog.getNumber();

        // Если основной телефон не в списке, добавляем его первым
        if (!allNumbers.contains(phone) && !phone.isEmpty()) {
            allNumbers.prepend(phone);
        }
        int Day = birthDate.toInt();int Month = birthMonth.toInt(); int Year = birthYear.toInt();

        BirthDate birth(Year, Month, Day);

        // Добавляем контакт в phoneBook со всеми номерами
        bool success = phoneBook.addContact(firstName, lastName, surname, email, allNumbers, birth);

        if (success) {
                if (DbManager::instance().isConnected()) {
                    // Получаем последний добавленный контакт
                    int lastIndex = phoneBook.getContactCount() - 1;
                    Contact* newContact = phoneBook.getContact(lastIndex);

                    if (newContact) {
                        int savedId = 0;
                        // Сохраняем в БД
                        if (DbManager::instance().saveContact(*newContact, &savedId)) {
                            newContact->setId(savedId);
                            ui->statusbar->showMessage(QString("Контакт добавлен в базу данных (ID: %1)").arg(savedId), 3000);
                        } else {
                            ui->statusbar->showMessage("Контакт добавлен, но ошибка сохранения в БД", 3000);
                        }

                        // Также сохраняем в файл
                        phoneBook.SaveInFile("backup_phonebook.txt");
                    }
                }

                updateTable(); // Обновляем таблицу
            } else {
                QMessageBox::warning(this, "Ошибка", "Не удалось добавить контакт. Проверьте введенные данные.");
            }
        }
}

void mainwindow::on_btnEdit_clicked(){
    int selectedIndex = getSelectedContactIndex();
    if (selectedIndex == -1) {
        QMessageBox::warning(this, "Редактирование", "Выберите контакт для редактирования");
        return;
    }

    // Получаем выбранный контакт
    Contact* contact = phoneBook.getContact(selectedIndex);
    if (!contact) {
        QMessageBox::warning(this, "Ошибка", "Не удалось получить контакт");
        return;
    }

    // Создаем диалог редактирования
    ContactDialog dialog(*contact, this);

    if (dialog.exec() == QDialog::Accepted) {
        // Получаем новые данные из диалога
        QString newFirstName = dialog.getFirstName();
        QString newLastName = dialog.getLastName();
        QString newSurname = dialog.getSurname();
        QString newEmail = dialog.getEmail();
        QString newPhone = dialog.getPhoneNumber();

        // Получаем ВСЕ номера из обновленного контакта (включая добавленные)
        Contact& updatedContact = dialog.getContact();
        QList<QString> allNewNumbers = updatedContact.getNumber();

        // Проверяем, изменились ли данные
        if (newFirstName == contact->getFirstName() &&
            newLastName == contact->getLastName() &&
            newSurname == contact->getSurname() &&
            newEmail == contact->getEmail() &&
            !allNewNumbers.isEmpty() &&
            allNewNumbers.first() == (contact->getNumber().isEmpty() ? "" : contact->getNumber().first())) {

            ui->statusbar->showMessage("Данные не изменились", 2000);
            return;
        }

        // Валидация данных
        Contact tempContact;
        if (!tempContact.ValidationName(newFirstName) ||
            !tempContact.ValidationName(newLastName) ||
            !tempContact.ValidationName(newSurname) ||
            !tempContact.ValidationEmail(newEmail) ||
            (!allNewNumbers.isEmpty() && !tempContact.ValidationNumber(allNewNumbers.first()))) {

            qDebug() << "Некорректные данные для обновления контакта" << Qt::endl;
            return;
        }

        // Обновляем каждое поле
        bool success = true;
        success = success && phoneBook.editFirstName(selectedIndex, newFirstName);
        success = success && phoneBook.editLastName(selectedIndex, newLastName);
        success = success && phoneBook.editSurname(selectedIndex, newSurname);
        success = success && phoneBook.editEmail(selectedIndex, newEmail);

        // Обновляем основной телефон (если есть)
        if (!allNewNumbers.isEmpty()) {
            success = success && phoneBook.editNumber(selectedIndex, allNewNumbers.first());
        }

        if (success) {
            // Получаем обновленный контакт
            Contact* updatedContactInList = phoneBook.getContact(selectedIndex);

            // Обновляем в БД если подключение есть
            if (DbManager::instance().isConnected() && updatedContactInList) {
                if (DbManager::instance().updateContact(*updatedContactInList)) {
                    ui->statusbar->showMessage(
                        QString("Контакт '%1 %2' обновлен в БД").arg(newLastName).arg(newFirstName),
                        3000
                    );
                } else {
                    ui->statusbar->showMessage(
                        QString("Контакт обновлен, но ошибка обновления в БД").arg(newLastName).arg(newFirstName),
                        3000
                    );
                }

                // Сохраняем резервную копию в файл
                phoneBook.SaveInFile("backup_phonebook.txt");
            }

            updateTable(); // Обновляем таблицу
        } else {
            QMessageBox::warning(this, "Ошибка",
                "Не удалось обновить контакт. Проверьте введенные данные.");
        }
    }
}

void mainwindow::on_btnDelete_clicked() {
    int selectedRow = getSelectedContactIndex();
    if (selectedRow == -1) {
        QMessageBox::warning(this, "Удаление", "Выберите контакт для удаления");
        return;
    }

    // Получаем реальный индекс контакта в PhoneBook
    int actualIndex = getActualContactIndex(selectedRow);
    if (actualIndex == -1) {
        QMessageBox::warning(this, "Ошибка", "Не удалось найти контакт в списке");
        return;
    }

    // Используем actualIndex вместо selectedRow
    Contact* contactToDelete = phoneBook.getContact(actualIndex);
    if (!contactToDelete) {
        QMessageBox::warning(this, "Ошибка", "Не удалось получить контакт");
        return;
    }

    // Сохраняем данные контакта ДО удаления
    int contactId = contactToDelete->getIndex();
    QString contactFirstName = contactToDelete->getFirstName();
    QString contactLastName = contactToDelete->getLastName();
    QString contactEmail = contactToDelete->getEmail();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Удаление",
                                 QString("Вы уверены, что хотите удалить контакт %1 %2?")
                                 .arg(contactLastName).arg(contactFirstName),
                                 QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Удаляем из PhoneBook
        if (phoneBook.removeContact(selectedRow)) {
            // Удаляем из БД если есть подключение
            if (DbManager::instance().isConnected()) {
                bool dbDeleted = false;

                // Способ 1: Удаляем по ID если он есть
                if (contactId > 0) {
                    dbDeleted = DbManager::instance().deleteContact(contactId);
                    if (dbDeleted) {
                        qDebug() << "Контакт удален из БД по ID:" << contactId;
                    }
                }

                // Способ 2: Если не удалось по ID, пытаемся найти и удалить по данным
                if (!dbDeleted) {
                    // Загружаем все контакты из БД и ищем совпадение
                    QList<Contact> dbContacts = DbManager::instance().loadAllContacts();
                    for (const Contact& dbContact : dbContacts) {
                        if (dbContact.getFirstName() == contactFirstName &&
                            dbContact.getLastName() == contactLastName &&
                            dbContact.getEmail() == contactEmail) {

                            int dbContactId = dbContact.getIndex();
                            dbDeleted = DbManager::instance().deleteContact(dbContactId);
                            if (dbDeleted) {
                                qDebug() << "Контакт удален из БД по данным. ID был:" << dbContactId;
                            }
                            break;
                        }
                    }
                }

                if (!dbDeleted) {
                    qDebug() << "Не удалось удалить контакт из БД";
                    QMessageBox::warning(this, "Внимание",
                        "Контакт удален из программы, но не удалось удалить его из базы данных.");
                }
            }

            // Обновляем таблицу
            updateTable();

            // Сохраняем в файл
            phoneBook.SaveInFile("phonebook.txt");

            // Обновляем статус бар
            ui->statusbar->showMessage(
                QString("Контакт '%1 %2' удален").arg(contactLastName).arg(contactFirstName),
                3000);
        } else {
            QMessageBox::warning(this, "Ошибка", "Не удалось удалить контакт");
        }
    }
}
void mainwindow::on_btnSearch_clicked(){
    QString searchText = ui->editSearch->text().trimmed();

    if (searchText.isEmpty()) {
        // Если поле поиска пустое, показываем все контакты
        updateTable();
        ui->statusbar->showMessage("Показаны все контакты", 2000);
        return;
    }

    // Получаем результаты поиска
    QList<Contact> searchResults = phoneBook.searchContacts(searchText);

    if (searchResults.isEmpty()) {
        QMessageBox::information(this, "Поиск",
            QString("Контакты по запросу '%1' не найдены").arg(searchText));
        return;
    }

    // Отображаем только найденные контакты
    showSearchResults(searchResults);
    ui->statusbar->showMessage(
        QString("Найдено контактов: %1").arg(searchResults.size()),
        3000);
}

void mainwindow::on_comboSort_currentIndexChanged(int index){
    switch(index) {
        case 0: // "Сортировка..." - не сортируем
            break;
        case 1: // По имени
            phoneBook.sortByName();
            ui->statusbar->showMessage("Сортировка по имени", 2000);
            break;
        case 2: // По фамилии
            phoneBook.sortByLastName();
            ui->statusbar->showMessage("Сортировка по фамилии", 2000);
            break;
        case 3: // По email
            phoneBook.sortByEmail();
            ui->statusbar->showMessage("Сортировка по email", 2000);
            break;
    }

    updateTable(); // Обновляем таблицу с отсортированными данными
}

void mainwindow::on_actionSave_triggered(){
    // Предлагаем два варианта сохранения
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Сохранение");
        msgBox.setText("Выберите способ сохранения:");
        msgBox.addButton("Только в файл", QMessageBox::AcceptRole);
        msgBox.addButton("В файл и БД", QMessageBox::AcceptRole);
        msgBox.addButton("Отмена", QMessageBox::RejectRole);

        int result = msgBox.exec();

        if (result == 0) { // Только в файл
            QString fileName = QFileDialog::getSaveFileName(this,
                                                           "Сохранить телефонную книгу",
                                                           "",
                                                      "Text Files (*.txt)");
            if (!fileName.isEmpty()) {
                if (phoneBook.SaveInFile(fileName)) {
                    ui->statusbar->showMessage("Файл сохранен", 3000);
                } else {
                    QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл");
                }
            }
        } else if (result == 1) { // В файл и БД
            QString fileName = QFileDialog::getSaveFileName(this,
                                                           "Создать резервную копию",
                                                           "backup_phonebook.txt",
                                                           "Text Files (*.txt)");
            if (!fileName.isEmpty()) {
                if (DbManager::instance().isConnected()) {
                    if (DbManager::instance().backupToFile(fileName)) {
                        ui->statusbar->showMessage("Резервная копия создана", 3000);
                    } else {
                        QMessageBox::critical(this, "Ошибка", "Не удалось создать резервную копию");
                    }
                } else {
                    QMessageBox::warning(this, "Предупреждение",
                                        "Нет подключения к БД. Сохранение только в файл.");
                    if (phoneBook.SaveInFile(fileName)) {
                        ui->statusbar->showMessage("Файл сохранен", 3000);
                    } else {
                        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл");
                    }
                }
            }
        }
    }

void mainwindow::showSearchResults(const QList<Contact>& contacts)
{
    // Очищаем таблицу
    clearTable();

    for (const Contact& contact : contacts) {
        // Собираем ФИО
        QString fio = contact.getLastName() + " " +
                     contact.getFirstName() + " " +
                     contact.getSurname();

        // Получаем телефон
        QString phone = "Нет телефона";
        QList<QString> numbers = contact.getNumber();
        if (!numbers.isEmpty()) {
            phone = numbers.first();
        }

        // Добавляем строку в таблицу
        int row = ui->tableContacts->rowCount();
        ui->tableContacts->insertRow(row);

        ui->tableContacts->setItem(row, 0, new QTableWidgetItem(fio));
        ui->tableContacts->setItem(row, 1, new QTableWidgetItem(phone));
        ui->tableContacts->setItem(row, 2, new QTableWidgetItem(contact.getEmail()));
    }

    ui->tableContacts->resizeColumnsToContents();
}

void mainwindow::updateTable()
{
    // Просто показываем все контакты
    showSearchResults(phoneBook.getAllContacts());
    ui->statusbar->showMessage(
        QString("Контактов: %1").arg(phoneBook.getContactCount()),
        2000);
}

void mainwindow::clearTable()
{
    ui->tableContacts->setRowCount(0);
}

int mainwindow::getSelectedContactIndex() const
{
    QList<QTableWidgetItem*> selected = ui->tableContacts->selectedItems();
    if (selected.isEmpty()) {
        return -1;
    }

    int row = selected.first()->row();

    // Проверяем, что строка существует в таблице
    if (row < 0 || row >= ui->tableContacts->rowCount()) {
        qDebug() << "Ошибка: выбранная строка" << row << "выходит за пределы таблицы";
        return -1;
    }

    return row;
}

int mainwindow::getActualContactIndex(int tableRow) const
{
    // Получаем данные из таблицы
    QTableWidgetItem* item = ui->tableContacts->item(tableRow, 0);
    if (!item) return -1;

    QString fio = item->text();
    QStringList fioParts = fio.split(" ");
    if (fioParts.size() < 3) return -1;

    QString lastName = fioParts[0];
    QString firstName = fioParts[1];

    // Ищем контакт в phoneBook
    QList<Contact> allContacts = phoneBook.getAllContacts();
    for (int i = 0; i < allContacts.size(); i++) {
        if (allContacts[i].getLastName() == lastName &&
            allContacts[i].getFirstName() == firstName) {
            return i;
        }
    }

    return -1;
}

void mainwindow::addSampleData()
{
    QStringList firstNames = {"Иван", "Петр", "Мария", "Анна", "Сергей"};
    QStringList lastNames = {"Иванов", "Петров", "Сидорова", "Смирнова", "Кузнецов"};
    QStringList surnames = {"Иванович", "Петрович", "Александровна", "Владимировна", "Дмитриевич"};

    for (int i = 0; i < firstNames.size(); ++i) {
        QString firstName = firstNames[i];
        QString lastName = lastNames[i];
        QString surname = surnames[i];
        QString email = QString("%1.%2@mail.ru").arg(firstName.toLower()).arg(lastName.toLower());
        QList <QString> phones = {QString("+7(999)111-22-%1").arg(33 + i, 2, 10, QChar('0'))};
        BirthDate birth = BirthDate(1, 1, 2000);
        phoneBook.addContact(firstName, lastName, surname, email, phones, birth);
    }
}
