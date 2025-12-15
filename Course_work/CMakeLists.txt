cmake_minimum_required(VERSION 3.31)
project(Course_work)

set(CMAKE_CXX_STANDARD 17)  # Лучше использовать 17 или 14 для Qt5
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем автоматическую обработку мета-объектов Qt
set(CMAKE_AUTOMOC ON)  # ОБЯЗАТЕЛЬНО для Qt классов с Q_OBJECT
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 5.14.2 REQUIRED COMPONENTS Core)


add_executable(Course_work main.cpp
        Contact.cpp
        Contact.h
        PhoneBook.cpp
        PhoneBook.h
        BirthDate.cpp
        BirthDate.h)
    target_link_libraries(Course_work
        Qt5::Core
    )
    target_include_directories(Course_work PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
