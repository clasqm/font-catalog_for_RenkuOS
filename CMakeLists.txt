cmake_minimum_required(VERSION 3.5)
project(FontCatalog)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets PrintSupport)

add_executable(FontCatalog
  main.cpp
  mainwindow.cpp
  mainwindow.h
  pleasewaitdialog.cpp
  pleasewaitdialog.h
  MainWindow.ui
  PleaseWait.ui
  resource.qrc
)

target_link_libraries(FontCatalog PRIVATE Qt5::Widgets Qt5::PrintSupport be)
