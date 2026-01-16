#ifndef ADDPHONEDIALOG_H
#define ADDPHONEDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>

class AddPhoneDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddPhoneDialog(QWidget *parent = nullptr);
    QString getPhoneNumber() const;  // Получить введенный номер

private slots:
    void onOkClicked();
    void onCancelClicked();

private:
    bool validateInput();  // Проверить введенные данные
    QLineEdit *editPhone;  // Поле для ввода номера
    QPushButton *btnOk;
    QPushButton *btnCancel;
};

#endif // ADDPHONEDIALOG_H
