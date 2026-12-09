find_package(Qt6 6.6 REQUIRED COMPONENTS DBus)

add_executable(fluffy-gaming-service service.cpp)
set_target_properties(fluffy-gaming-service PROPERTIES AUTOMOC ON)
target_link_libraries(fluffy-gaming-service PRIVATE Qt6::DBus)
install(TARGETS fluffy-gaming-service RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(PROGRAMS fluffy-track-game DESTINATION "${CMAKE_INSTALL_BINDIR}")
configure_file(org.fluffyos.Gaming.service.in org.fluffyos.Gaming.service @ONLY)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/org.fluffyos.Gaming.service"
    DESTINATION "${CMAKE_INSTALL_DATADIR}/dbus-1/services")
