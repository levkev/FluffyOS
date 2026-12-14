cmake_minimum_required(VERSION 3.22)
project(FluffyHub VERSION 0.1.0 LANGUAGES C CXX)

find_package(Qt6 6.6 REQUIRED COMPONENTS Quick DBus Concurrent Widgets)
find_package(KF6Config REQUIRED)
qt_standard_project_setup(REQUIRES 6.6)

qt_add_executable(fluffy-hub main.cpp offlineguide.cpp offlineguide.h appearanceprofiles.cpp appearanceprofiles.h nativeprofilesettings.cpp nativeprofilesettings.h docklayout.cpp docklayout.h motionsettings.cpp motionsettings.h readiness.cpp readiness.h)
qt_add_resources(fluffy-hub dock_layout PREFIX "/fluffyos" FILES dock-layout.js native-profile.js
    layout-presets.js appearance-presets.json)
qt_add_resources(fluffy-hub launcher_plan PREFIX "/fluffyos" BASE ../../config
    FILES ../../config/package-plan.json)
include(../../desktop/services/Appearance.cmake)
target_fluffyos_appearance(fluffy-hub)
set_source_files_properties(../../desktop/services/CardSurface.qml PROPERTIES QT_RESOURCE_ALIAS CardSurface.qml)
set_source_files_properties(../../desktop/services/DensityMetrics.qml PROPERTIES QT_RESOURCE_ALIAS DensityMetrics.qml)
set_source_files_properties(../../desktop/services/WidgetViewport.qml PROPERTIES QT_RESOURCE_ALIAS WidgetViewport.qml)
set_source_files_properties(../../desktop/services/GamingModeControl.qml PROPERTIES QT_RESOURCE_ALIAS GamingModeControl.qml)
set_source_files_properties(../../desktop/services/GameLibraryView.qml PROPERTIES QT_RESOURCE_ALIAS GameLibraryView.qml)
set(wallpaper_ui ../../desktop/wallpapers/org.fluffyos.focalimage/contents/ui)
set_source_files_properties(${wallpaper_ui}/FocalImage.qml PROPERTIES QT_RESOURCE_ALIAS FocalImage.qml)
set_source_files_properties(${wallpaper_ui}/crop.js PROPERTIES QT_RESOURCE_ALIAS crop.js)
qt_add_qml_module(fluffy-hub
    URI FluffyOS.Hub
    QML_FILES Main.qml SetupPage.qml HelpPage.qml Personalise.qml CardSlider.qml AccentGradient.qml CouchDialog.qml DockEditor.qml LayoutEditor.qml MotionEditor.qml ProfileEditor.qml ../../desktop/services/CardSurface.qml
        ../../desktop/services/WidgetViewport.qml ../../desktop/services/DensityMetrics.qml
        ../../desktop/services/GamingModeControl.qml
        ../../desktop/services/GameLibraryView.qml
        ${wallpaper_ui}/FocalImage.qml ${wallpaper_ui}/crop.js
)
target_sources(fluffy-hub PRIVATE
    ../../desktop/services/desktopservices.cpp
    ../../desktop/services/desktopservices.h
    ../../desktop/services/gamingclient.cpp
    ../../desktop/services/gamingclient.h
    ../../desktop/services/libraryclient.cpp
    ../../desktop/services/libraryclient.h)
target_include_directories(fluffy-hub PRIVATE ../../desktop/services)
include(GNUInstallDirs)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LAUNCHER_INSTALL REQUIRED IMPORTED_TARGET flatpak polkit-gobject-1)
add_executable(fluffyos-flatpak-install flatpakinstall.c)
target_link_libraries(fluffyos-flatpak-install PRIVATE PkgConfig::LAUNCHER_INSTALL)
target_compile_definitions(fluffy-hub PRIVATE FLUFFYOS_VERSION="${PROJECT_VERSION}"
    FLUFFYOS_TRANSLATION_DIR="${CMAKE_INSTALL_FULL_DATADIR}/fluffyos/translations")
target_link_libraries(fluffy-hub PRIVATE Qt6::Quick Qt6::DBus Qt6::Concurrent Qt6::Widgets KF6::ConfigCore)
install(TARGETS fluffy-hub fluffyos-flatpak-install RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(FILES org.fluffyos.Hub.desktop DESTINATION "${CMAKE_INSTALL_DATADIR}/applications")
