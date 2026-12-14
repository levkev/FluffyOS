cmake_minimum_required(VERSION 3.22)
project(FluffyOS VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)
set(FLUFFYOS_VERSION "${PROJECT_VERSION}" CACHE STRING "FluffyOS package version")
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/experience-version" CONTENT "${FLUFFYOS_VERSION}\n")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/experience-version" DESTINATION "${CMAKE_INSTALL_DATADIR}/fluffyos")

include(CTest)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_package(Qt6 6.6 REQUIRED COMPONENTS LinguistTools)

set(germanCatalog "${CMAKE_CURRENT_SOURCE_DIR}/translations/fluffyos_de.ts")
set(germanTranslations "${CMAKE_CURRENT_BINARY_DIR}/fluffyos_de.qm")
add_custom_command(
    OUTPUT "${germanTranslations}"
    COMMAND Qt6::lrelease -nounfinished "${germanCatalog}" -qm "${germanTranslations}"
    DEPENDS "${germanCatalog}"
    VERBATIM
)
add_custom_target(fluffyos-translations ALL DEPENDS "${germanTranslations}")
install(FILES "${germanTranslations}" DESTINATION "${CMAKE_INSTALL_DATADIR}/fluffyos/translations")

add_subdirectory(apps/hub)
add_subdirectory(apps/bridge)
add_subdirectory(desktop/services)
add_subdirectory(desktop/gaming)

install(PROGRAMS desktop/terminal/fluffy-summary DESTINATION "${CMAKE_INSTALL_BINDIR}")
install(FILES desktop/terminal/fastfetch.json desktop/terminal/fluffyos-compact.ansi
        DESTINATION "${CMAKE_INSTALL_DATADIR}/fluffyos")
install(FILES desktop/terminal/FluffyNeon.colorscheme DESTINATION "${CMAKE_INSTALL_DATADIR}/konsole")

function(add_fluffy_colorscheme preset scheme name)
    set(palette "${CMAKE_CURRENT_SOURCE_DIR}/config/theme/${preset}-palette.json")
    set(colors "${CMAKE_CURRENT_BINARY_DIR}/${scheme}.colors")
    add_custom_command(
        OUTPUT "${colors}"
        COMMAND Python3::Interpreter "${CMAKE_CURRENT_SOURCE_DIR}/tools/render-plasma-colors.py"
                --palette "${palette}" --scheme "${scheme}" --name "${name}" --output "${colors}"
        DEPENDS "${palette}"
                "${CMAKE_CURRENT_SOURCE_DIR}/tools/render-plasma-colors.py"
                "${CMAKE_CURRENT_SOURCE_DIR}/tools/palette.py"
        VERBATIM
    )
    add_custom_target(${preset}-colors ALL DEPENDS "${colors}")
    install(FILES "${colors}" DESTINATION "${CMAKE_INSTALL_DATADIR}/color-schemes")
endfunction()

add_fluffy_colorscheme(fluffy-neon FluffyNeon "Fluffy Neon")
add_fluffy_colorscheme(fluffy-dawn FluffyDawn "Fluffy Dawn")
add_fluffy_colorscheme(fluffy-high-contrast FluffyHighContrast "Fluffy High Contrast")

if(BUILD_TESTING)
    add_test(NAME artwork-removal COMMAND sh
        "${PROJECT_SOURCE_DIR}/tests/artwork-removal-test.sh")

    find_package(Qt6 6.6 REQUIRED COMPONENTS Test DBus Qml Quick)
    find_package(KF6Config REQUIRED)

    add_executable(launcher-icons-test tests/launcher-icons-test.cpp)
    set_target_properties(launcher-icons-test PROPERTIES AUTOMOC ON)
    target_compile_definitions(launcher-icons-test PRIVATE
        FLUFFYOS_LAUNCHER_ICON_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/brand/launcher")
    target_link_libraries(launcher-icons-test PRIVATE Qt6::Gui Qt6::Test)
    add_test(NAME launcher-icons COMMAND launcher-icons-test)

    add_executable(localization-test tests/localization-test.cpp)
    set_target_properties(localization-test PROPERTIES AUTOMOC ON)
    target_include_directories(localization-test PRIVATE desktop/services)
    target_compile_definitions(localization-test PRIVATE FLUFFYOS_TRANSLATION_DIR="${CMAKE_CURRENT_BINARY_DIR}")
    target_link_libraries(localization-test PRIVATE Qt6::Test)
    add_dependencies(localization-test fluffyos-translations)
    add_test(NAME german-localization COMMAND localization-test languageFallback)
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        add_test(NAME english-language-priority COMMAND localization-test preferEnglish)
        set_tests_properties(english-language-priority PROPERTIES
            ENVIRONMENT "LANG=en_US.UTF-8;LANGUAGE=en_US:de")
    endif()

    add_executable(offline-guide-test tests/offline-guide-test.cpp
        apps/hub/offlineguide.cpp apps/hub/offlineguide.h)
    set_target_properties(offline-guide-test PROPERTIES AUTOMOC ON)
    target_include_directories(offline-guide-test PRIVATE apps/hub)
    target_link_libraries(offline-guide-test PRIVATE Qt6::Test Qt6::DBus)
    add_test(NAME offline-guide COMMAND offline-guide-test)

    add_executable(motion-settings-test tests/motion-settings-test.cpp
        apps/hub/motionsettings.cpp apps/hub/motionsettings.h)
    set_target_properties(motion-settings-test PROPERTIES AUTOMOC ON)
    target_include_directories(motion-settings-test PRIVATE apps/hub)
    target_link_libraries(motion-settings-test PRIVATE Qt6::Test Qt6::DBus KF6::ConfigCore)
    add_test(NAME motion-settings COMMAND motion-settings-test)

    add_executable(appearance-test tests/appearance-test.cpp)
    set_target_properties(appearance-test PROPERTIES AUTOMOC ON)
    include(desktop/services/Appearance.cmake)
    target_fluffyos_appearance(appearance-test)
    target_link_libraries(appearance-test PRIVATE Qt6::Test)
    add_test(NAME appearance-settings COMMAND appearance-test)

    add_executable(appearance-profiles-test tests/appearance-profiles-test.cpp
        apps/hub/appearanceprofiles.cpp apps/hub/appearanceprofiles.h
        apps/hub/nativeprofilesettings.cpp apps/hub/nativeprofilesettings.h
        apps/hub/motionsettings.cpp apps/hub/motionsettings.h)
    set_target_properties(appearance-profiles-test PROPERTIES AUTOMOC ON)
    target_include_directories(appearance-profiles-test PRIVATE apps/hub)
    target_fluffyos_appearance(appearance-profiles-test)
    qt_add_resources(appearance-profiles-test native_profile_test PREFIX "/"
        FILES apps/hub/native-profile.js apps/hub/layout-presets.js)
    qt_add_resources(appearance-profiles-test preset_test PREFIX "/fluffyos" BASE apps/hub FILES apps/hub/appearance-presets.json)
    target_link_libraries(appearance-profiles-test PRIVATE Qt6::Test Qt6::DBus Qt6::Qml)
    add_test(NAME appearance-profiles COMMAND appearance-profiles-test)

    add_executable(widget-viewport-test tests/widget-viewport-test.cpp)
    set_target_properties(widget-viewport-test PROPERTIES AUTOMOC ON)
    qt_add_resources(widget-viewport-test widget_viewport_test PREFIX "/" FILES
        desktop/services/WidgetViewport.qml desktop/services/GameLibraryView.qml desktop/services/DensityMetrics.qml
        desktop/services/CardSurface.qml
        desktop/widgets/org.fluffyos.desktopcards/contents/ui/PercentSensor.qml)
    qt_add_resources(widget-viewport-test motion_dialog_test PREFIX "/desktop/services"
        BASE apps/hub FILES apps/hub/MotionEditor.qml apps/hub/CardSlider.qml)
    add_dependencies(widget-viewport-test fluffyos-translations)
    target_link_libraries(widget-viewport-test PRIVATE Qt6::Test Qt6::Quick)
    add_test(NAME desktop-widget-viewport COMMAND widget-viewport-test)
    set_tests_properties(desktop-widget-viewport PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software")

    add_executable(wallpaper-crop-test tests/wallpaper-crop-test.cpp)
    set_target_properties(wallpaper-crop-test PROPERTIES AUTOMOC ON)
    qt_add_resources(wallpaper-crop-test wallpaper_crop_test PREFIX "/" FILES
        desktop/wallpapers/org.fluffyos.focalimage/contents/ui/crop.js)
    target_link_libraries(wallpaper-crop-test PRIVATE Qt6::Test Qt6::Qml)
    add_test(NAME wallpaper-crop COMMAND wallpaper-crop-test)

    add_executable(dock-layout-test tests/dock-layout-test.cpp)
    set_target_properties(dock-layout-test PROPERTIES AUTOMOC ON)
    qt_add_resources(dock-layout-test dock_layout_test PREFIX "/" FILES apps/hub/dock-layout.js)
    target_link_libraries(dock-layout-test PRIVATE Qt6::Test Qt6::Qml)
    add_test(NAME dock-layout COMMAND dock-layout-test)

    add_executable(desktop-services-test tests/desktop-services-test.cpp
        desktop/services/desktopservices.cpp desktop/services/desktopservices.h)
    set_target_properties(desktop-services-test PROPERTIES AUTOMOC ON)
    target_include_directories(desktop-services-test PRIVATE desktop/services)
    target_link_libraries(desktop-services-test PRIVATE Qt6::Test Qt6::DBus)
    qt_add_resources(desktop-services-test launcher_plan PREFIX "/fluffyos" BASE config
        FILES config/package-plan.json)
    add_test(NAME desktop-launchers COMMAND desktop-services-test)

    add_executable(windows-file-test tests/windows-file-test.cpp apps/bridge/windowsfile.cpp)
    set_target_properties(windows-file-test PROPERTIES AUTOMOC ON)
    target_include_directories(windows-file-test PRIVATE apps/bridge)
    target_link_libraries(windows-file-test PRIVATE Qt6::Test)
    add_test(NAME bridge-file-types COMMAND windows-file-test)

    add_executable(bridge-jobs-test tests/bridge-jobs-test.cpp
        apps/bridge/jobs.cpp apps/bridge/payload.cpp apps/bridge/games.cpp)
    set_target_properties(bridge-jobs-test PROPERTIES AUTOMOC ON)
    target_include_directories(bridge-jobs-test PRIVATE apps/bridge)
    target_link_libraries(bridge-jobs-test PRIVATE Qt6::Test)
    add_test(NAME bridge-jobs COMMAND bridge-jobs-test)

    add_executable(bridge-bottles-test tests/bridge-bottles-test.cpp apps/bridge/bottles.cpp)
    set_target_properties(bridge-bottles-test PROPERTIES AUTOMOC ON)
    target_include_directories(bridge-bottles-test PRIVATE apps/bridge)
    target_link_libraries(bridge-bottles-test PRIVATE Qt6::Test)
    add_test(NAME bridge-bottles COMMAND bridge-bottles-test)

    add_executable(gaming-policy-test tests/gaming-policy-test.cpp)
    target_include_directories(gaming-policy-test PRIVATE desktop/gaming)
    add_test(NAME gaming-policy COMMAND gaming-policy-test)
    add_test(NAME palette-contrast COMMAND Python3::Interpreter
        "${PROJECT_SOURCE_DIR}/tools/check-palette.py")
    add_test(NAME kde-high-contrast COMMAND Python3::Interpreter
        "${PROJECT_SOURCE_DIR}/tools/check-kde-contrast.py" "${PROJECT_BINARY_DIR}/FluffyHighContrast.colors")
    add_test(NAME kde-light-contrast COMMAND Python3::Interpreter
        "${PROJECT_SOURCE_DIR}/tools/check-kde-contrast.py" "${PROJECT_BINARY_DIR}/FluffyDawn.colors"
        --minimum-text 4.5)
    add_test(NAME image-license-inventory COMMAND Python3::Interpreter
        "${PROJECT_SOURCE_DIR}/tests/image-license-inventory-test.py")
endif()

install(DIRECTORY desktop/global-themes/org.fluffyos.neon
    DESTINATION "${CMAKE_INSTALL_DATADIR}/plasma/look-and-feel")

install(DIRECTORY desktop/widgets/org.fluffyos.navigation desktop/widgets/org.fluffyos.desktopcards
    DESTINATION "${CMAKE_INSTALL_DATADIR}/plasma/plasmoids")

install(DIRECTORY desktop/widgets/org.fluffyos.identity
    DESTINATION "${CMAKE_INSTALL_DATADIR}/plasma/plasmoids")
install(FILES assets/brand/FluffyOS.png
    DESTINATION "${CMAKE_INSTALL_DATADIR}/plasma/plasmoids/org.fluffyos.identity/contents/images")
foreach(size IN ITEMS 16 24 32 48 64 128)
    install(FILES "assets/brand/launcher/${size}.png"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/${size}x${size}/apps"
        RENAME org.fluffyos.Hub.png)
endforeach()
install(DIRECTORY desktop/wallpapers/FluffyNeonCity
    DESTINATION "${CMAKE_INSTALL_DATADIR}/wallpapers")
install(FILES assets/wallpapers/bg-fluffy-neon-1.png
    DESTINATION "${CMAKE_INSTALL_DATADIR}/wallpapers/FluffyNeonCity/contents/images"
    RENAME 1672x941.png)
install(DIRECTORY desktop/wallpapers/FluffyOSPresets
    DESTINATION "${CMAKE_INSTALL_DATADIR}/wallpapers")
install(FILES
    assets/wallpapers/bg-fluffy-neon-2.png
    assets/wallpapers/bg-cyber-ice-4.png
    assets/wallpapers/bg-sakura-night-6.png
    assets/wallpapers/bg-midnight-stealth-8.png
    assets/wallpapers/bg-light-9.png
    assets/wallpapers/bg-light-10.png
    assets/wallpapers/bg-foresty-green-11.png
    assets/wallpapers/bg-foresty-green-12.png
    DESTINATION "${CMAKE_INSTALL_DATADIR}/wallpapers/FluffyOSPresets")
install(DIRECTORY desktop/wallpapers/org.fluffyos.focalimage
    DESTINATION "${CMAKE_INSTALL_DATADIR}/plasma/wallpapers")
