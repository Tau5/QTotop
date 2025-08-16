cmake_minimum_required(VERSION 3.31)
project(qtotop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

find_package(nlohmann_json REQUIRED)

qt_standard_project_setup()

add_subdirectory(Totop)

include_directories(
        Totop/include
)

add_executable(qtotop
        main_window.ui
        new_token.ui
        token.ui
        new_token.h
        main.cpp
        main_window.cpp
        main_window.h
        token.cpp
        token.h
        controller.cpp
        controller.h
        new_token.cpp
        token_widget.cpp
        token_widget.h
)

target_link_libraries(qtotop
        Qt::Core
        Qt::Gui
        Qt::Widgets
        totop
        nlohmann_json::nlohmann_json
)

add_compile_options(qtotop --fsanitize=thread)

