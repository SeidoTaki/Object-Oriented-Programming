cmake_minimum_required(VERSION 3.31)
project(Course_work)

set(CMAKE_CXX_STANDARD 26)

add_executable(Course_work main.cpp
        Contact.cpp
        Contact.h
        PhoneBook.cpp
        PhoneBook.h
        BirthDate.cpp
        BirthDate.h)
