cmake_minimum_required(VERSION 3.16)
project(GIBDD_SecureDB CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем Qt5
set(Qt5_DIR "/usr/lib/x86_64-linux-gnu/cmake/Qt5/")
find_package(Qt5 REQUIRED COMPONENTS Widgets)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Подключаем папку include
include_directories(include)

add_executable(GIBDD_SecureDB
        main.cpp
        src/utils.cpp
        src/auth.cpp
        src/database.cpp
        src/processing.cpp
        src/mainwindow.cpp
        include/mainwindow.h
        src/adddialog.cpp
        include/adddialog.h
)

# Линкуем Qt5
target_link_libraries(GIBDD_SecureDB PRIVATE Qt5::Widgets)