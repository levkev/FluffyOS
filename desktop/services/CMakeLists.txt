find_package(Qt6 6.6 REQUIRED COMPONENTS Qml DBus Gui)

add_library(fluffyosdesktopplugin MODULE desktopplugin.cpp desktopservices.cpp desktopservices.h gamingclient.cpp gamingclient.h libraryclient.cpp libraryclient.h screenlockstate.cpp screenlockstate.h)
set_target_properties(fluffyosdesktopplugin PROPERTIES AUTOMOC ON)
target_compile_definitions(fluffyosdesktopplugin PRIVATE
    FLUFFYOS_TRANSLATION_DIR="${CMAKE_INSTALL_FULL_DATADIR}/fluffyos/translations")
include(Appearance.cmake)
target_fluffyos_appearance(fluffyosdesktopplugin)
target_link_libraries(fluffyosdesktopplugin PRIVATE Qt6::Qml Qt6::DBus)
set(moduleDir "${CMAKE_INSTALL_LIBDIR}/qt6/qml/FluffyOS/Desktop")
install(TARGETS fluffyosdesktopplugin LIBRARY DESTINATION "${moduleDir}")
install(FILES qmldir CardSurface.qml DensityMetrics.qml WidgetViewport.qml GamingModeControl.qml GameLibraryView.qml DESTINATION "${moduleDir}")
