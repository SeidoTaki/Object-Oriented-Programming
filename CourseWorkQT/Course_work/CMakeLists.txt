cmake_minimum_required(VERSION 3.16)  # Qt 5 требует минимум 3.16
project(Course_work)
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

# Если используете QDebug, QFile и т.д., нужно:
target_link_libraries(YourTargetName Qt5::Core Qt5::Gui Qt5::Widgets)

set(CMAKE_CXX_STANDARD 17) 
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/Qt5.14.2")
set(CMAKE_PREFIX_PATH "C:/Qt/Qt5.14.2" CACHE PATH "" FORCE)


add_executable(Course_work
    main.cpp
    Contact.cpp
    Contact.h
    PhoneBook.cpp
    PhoneBook.h
    BirthDate.cpp
    BirthDate.h
)



