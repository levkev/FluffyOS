function(target_fluffyos_appearance target)
    set(sourceDir "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
    set(paletteDir "${sourceDir}/../../config/theme")
    target_sources(${target} PRIVATE "${sourceDir}/appearance.cpp" "${sourceDir}/appearance.h")
    target_include_directories(${target} PRIVATE "${sourceDir}")
    qt_add_resources(${target} "${target}-appearance"
        PREFIX "/fluffyos"
        BASE "${paletteDir}"
        FILES "${paletteDir}/fluffy-neon-palette.json")
endfunction()
