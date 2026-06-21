cmake_minimum_required(VERSION 3.16)
project(MoyaZapisnayaKnizhka VERSION 1.0 LANGUAGES CXX)

# --- Стандарт языка ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Автоматическая обработка Qt-специфики ---
set(CMAKE_AUTOMOC ON)   # обработка макроса Q_OBJECT (сигналы/слоты)
set(CMAKE_AUTORCC ON)   # обработка ресурсов .qrc (если появятся)
set(CMAKE_AUTOUIC ON)   # обработка .ui-файлов (если появятся)

# --- Поиск Qt6 ---
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# --- Исходные файлы ---
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/note.cpp
    src/note.h
    src/notebookmanager.cpp
    src/notebookmanager.h
)

# --- Исполняемый файл ---
add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)

# --- Удобные настройки для отладки в VS Code ---
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
