//
// Created by Леонид Большаков on 15/11/25.
//

#ifndef BIRTHDATE_H
#define BIRTHDATE_H



class BirthDate {
    int m_year;
    int m_month;
    int m_day;
public:
    //Конструкторы
    BirthDate();
    BirthDate( int year,  int month,  int day);
    BirthDate(const BirthDate &);
    //Сеттеры
    void setYear(int y);
    void setMonth(int m);
    void setDay(int d);
    int getYear() const;
    int getMonth() const;
    int getDay() const;
    //Перегрузка оператора присваивания
    BirthDate& operator=(const BirthDate& other) {
        m_year = other.m_year;
        m_month = other.m_month;
        m_day = other.m_day;
        return *this;
    }
};



#endif //BIRTHDATE_H
