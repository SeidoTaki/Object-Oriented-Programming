#include "mainwindow.h"
#include "ui_mainwindow.h"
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

    // Добавляем тестовые данные
    addSampleData();

    // Обновляем таблицу
    updateTable();

    // Обновляем статус бар
    ui->statusbar->showMessage("Готово. Контактов: " + QString::number(phoneBook.getContactCount()));
}

mainwindow::~mainwindow()
{
    delete ui;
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

        BirthDate birth(birthDate.toInt(), birthMonth.toInt(), birthYear.toInt());

        // Добавляем контакт в phoneBook со всеми номерами
        bool success = phoneBook.addContact(firstName, lastName, surname, email, allNumbers, birth);

        if (success) {
            updateTable(); // Обновляем таблицу
            ui->statusbar->showMessage("Контакт добавлен", 3000);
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
            updateTable(); // Обновляем таблицу
            ui->statusbar->showMessage(
                QString("Контакт '%1 %2' обновлен").arg(newLastName).arg(newFirstName),
                3000
            );
        } else {
            QMessageBox::warning(this, "Ошибка",
                "Не удалось обновить контакт. Проверьте введенные данные.");
        }
    }
}

void mainwindow::on_btnDelete_clicked(){
    int selectedRow = getSelectedContactIndex();
        if (selectedRow == -1) {
            QMessageBox::warning(this, "Удаление", "Выберите контакт для удаления");
            return;
        }

        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Удаление",
                                     "Вы уверены, что хотите удалить выбранный контакт?",
                                     QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            // Получаем индекс контакта в списке
            int contactIndex = selectedRow;

            // Удаляем из PhoneBook
            if (phoneBook.removeContact(contactIndex)) {
                // Обновляем таблицу
                updateTable();
                ui->statusbar->showMessage("Контакт удален", 3000);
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
    // Возвращаем индекс строки первого выбранного элемента
    return selected.first()->row();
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
