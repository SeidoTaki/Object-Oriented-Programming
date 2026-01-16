TEMPLATE = app
TARGET = CourseWorkQT
QT += core gui widgets sql
CONFIG += c++17


# Исходные файлы (все файлы из вашего скриншота)
SOURCES += \
    DbManager.cpp \
    contactdialog.cpp \
    main.cpp \
    Contact.cpp \
    PhoneBook.cpp \
    BirthDate.cpp \
    mainwindow.cpp

HEADERS += \
    Contact.h \
    DbManager.h \
    PhoneBook.h \
    BirthDate.h \
    contactdialog.h \
    mainwindow.h

# Пути для инклюдов
INCLUDEPATH += .

# Флаги компилятора
QMAKE_CXXFLAGS += -std=c++17 -Wall -Wextra

# Настройки отладки
CONFIG(debug, debug|release) {
    TARGET = $$join(TARGET,,,debug)
    QMAKE_CXXFLAGS += -g
} else {
    QMAKE_CXXFLAGS += -O2
}

FORMS += \
    mainwindow.ui
