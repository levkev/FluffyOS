cmake_minimum_required(VERSION 3.22)
project(FluffyHub VERSION 0.1.0 LANGUAGES CXX)

find_package(Qt6 6.6 REQUIRED COMPONENTS Quick DBus)
qt_standard_project_setup(REQUIRES 6.6)

qt_add_executable(fluffy-hub main.cpp)
include(../../desktop/services/Appearance.cmake)
target_fluffyos_appearance(fluffy-hub)
set_source_files_properties(../../desktop/services/CardSurface.qml PROPERTIES QT_RESOURCE_ALIAS CardSurface.qml)
qt_add_qml_module(fluffy-hub
    URI FluffyOS.Hub
    QML_FILES Main.qml Personalise.qml ../../desktop/services/CardSurface.qml
)
target_sources(fluffy-hub PRIVATE
    ../../desktop/services/desktopservices.cpp
    ../../desktop/services/desktopservices.h)
target_include_directories(fluffy-hub PRIVATE ../../desktop/services)
target_link_libraries(fluffy-hub PRIVATE Qt6::Quick Qt6::DBus)
include(GNUInstallDirs)
install(TARGETS fluffy-hub RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(FILES org.fluffyos.Hub.desktop DESTINATION "${CMAKE_INSTALL_DATADIR}/applications")
