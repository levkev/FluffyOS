function(target_fluffyos_appearance target)
    set(sourceDir "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
    set(paletteDir "${sourceDir}/../../config/theme")
    find_package(KF6Config REQUIRED)
    target_link_libraries(${target} PRIVATE Qt6::Gui KF6::ConfigCore)
    target_sources(${target} PRIVATE "${sourceDir}/appearance.cpp" "${sourceDir}/appearance.h")
    target_include_directories(${target} PRIVATE "${sourceDir}")
    qt_add_resources(${target} "${target}-appearance"
        PREFIX "/fluffyos"
        BASE "${paletteDir}"
        FILES "${paletteDir}/fluffy-neon-palette.json"
              "${paletteDir}/fluffy-dawn-palette.json"
              "${paletteDir}/fluffy-high-contrast-palette.json")
endfunction()
