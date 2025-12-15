//
// Created by Леонид Большаков on 15/11/25.
//

#include "BirthDate.h"
//BirthDate (конструкторы)
// Количество дней в месяце с учетом високосных годов
int daysInMonth(int month, int year) {
    switch (month) {
        case 2:
            return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ? 29 : 28;
        case 4: case 6: case 9: case 11:
            return 30;
        default:
            return 31;
    }
}
BirthDate::BirthDate(const BirthDate &bDate) {
    m_year = bDate.m_year;
    m_month = bDate.m_month;
    m_day = bDate.m_day;
}


BirthDate::BirthDate() {
    m_year = 1901;
    m_month = 1;
    m_day = 1;
}

BirthDate::BirthDate(const int year, const int month, const int day):m_year(year), m_month(month), m_day(day) {
    // Проверка года (1900-2025)
    if (year >= 1900 && year <= 2025) {
        m_year = year;
    } else {
        m_year = 1901; // Значение по умолчанию при ошибке
    }

    // Проверка месяца (1-12)
    if (month >= 1 && month <= 12) {
        m_month = month;
    } else {
        m_month = 1; // Значение по умолчанию при ошибке
    }

    // Проверка дня с учетом месяца и високосного года
    int maxDays = daysInMonth(m_month, m_year);
    if (day >= 1 && day <= maxDays) {
        m_day = day;
    } else {
        m_day = 1; // Значение по умолчанию при ошибке
    }
}
//Геттеры Birthdate
int BirthDate::getYear() const {
    return m_year;
}

int BirthDate::getMonth() const {
    return m_month;
}

int BirthDate::getDay() const {
    return m_day;
}
//Сеттеры BirthDate
void BirthDate::setYear(int y) {
    if (y > 1900 && y <= 2025)
        m_year = y;
}

void BirthDate::setMonth(int m) {
    if (m >= 1 && m <= 12) {
        m_month = m;
    }
}

void BirthDate::setDay(int d) {
    if (d >= 1 && d <= 31 && d < daysInMonth(getMonth(), getYear()))
        m_day = d;
}
