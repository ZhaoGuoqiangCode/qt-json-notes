cmake_minimum_required(VERSION 3.16)

project(QJsonStudy VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 找 Qt6 Widgets + Charts
find_package(QT NAMES Qt6 REQUIRED COMPONENTS Widgets Charts)
find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

# 定义可执行文件
qt_add_executable(QJsonStudy
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    jsonmanager.h jsonmanager.cpp
)

# 链接 Qt 库
target_link_libraries(QJsonStudy PRIVATE
    Qt6::Widgets
    Qt6::Charts
)

# macOS/iOS 的 bundle 设置（可选）
set_target_properties(QJsonStudy PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS QJsonStudy
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(QJsonStudy)
