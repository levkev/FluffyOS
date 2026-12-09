find_package(Qt6 6.6 REQUIRED COMPONENTS Qml DBus)

add_library(fluffyosdesktopplugin MODULE desktopplugin.cpp desktopservices.cpp desktopservices.h)
set_target_properties(fluffyosdesktopplugin PROPERTIES AUTOMOC ON)
target_link_libraries(fluffyosdesktopplugin PRIVATE Qt6::Qml Qt6::DBus)
set(moduleDir "${CMAKE_INSTALL_LIBDIR}/qt6/qml/FluffyOS/Desktop")
install(TARGETS fluffyosdesktopplugin LIBRARY DESTINATION "${moduleDir}")
install(FILES qmldir CardSurface.qml DESTINATION "${moduleDir}")
