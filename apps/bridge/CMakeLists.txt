find_package(Qt6 6.6 REQUIRED COMPONENTS Widgets Concurrent)

add_executable(fluffy-bridge main.cpp windowsfile.cpp bottles.cpp jobs.cpp payload.cpp games.cpp)
set_target_properties(fluffy-bridge PROPERTIES AUTOMOC ON)
target_include_directories(fluffy-bridge PRIVATE ../../desktop/services)
target_compile_definitions(fluffy-bridge PRIVATE
    FLUFFYOS_TRANSLATION_DIR="${CMAKE_INSTALL_FULL_DATADIR}/fluffyos/translations")
target_link_libraries(fluffy-bridge PRIVATE Qt6::Widgets Qt6::Concurrent)
install(TARGETS fluffy-bridge RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(FILES org.fluffyos.Bridge.desktop DESTINATION "${CMAKE_INSTALL_DATADIR}/applications")
