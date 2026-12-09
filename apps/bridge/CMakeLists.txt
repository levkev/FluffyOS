find_package(Qt6 6.6 REQUIRED COMPONENTS Widgets Concurrent)

add_executable(fluffy-bridge main.cpp windowsfile.cpp bottles.cpp jobs.cpp payload.cpp games.cpp)
target_link_libraries(fluffy-bridge PRIVATE Qt6::Widgets Qt6::Concurrent)
install(TARGETS fluffy-bridge RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(FILES org.fluffyos.Bridge.desktop DESTINATION "${CMAKE_INSTALL_DATADIR}/applications")
