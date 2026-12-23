set(module_target QavsiIconsPhosphor)
set(module_export QavsiIconsPhosphorTargets)
add_library(${module_target})
qt_add_qml_module(${module_target}
    URI Qavsi.Icons.Phosphor
    PLUGIN_TARGET ${module_target}Plugin
    CLASS_NAME PhosphorPlugin
    NO_GENERATE_PLUGIN_SOURCE
    NO_PLUGIN_OPTIONAL
    IMPORTS TARGET QavsiIconsCore
    SOURCES phosphoricons.h phosphoricons.cpp
    QML_FILES PhosphorGlyph.qml
    RESOURCES fonts/Phosphor.codepoints
        fonts/LICENSE fonts/provenance.json
    OUTPUT_TARGETS module_auxiliary_targets)
include("${PROJECT_SOURCE_DIR}/cmake/StaticPluginWorkaround.cmake")
target_sources(${module_target}Plugin PRIVATE phosphorplugin.cpp)
target_link_libraries(${module_target}Plugin PRIVATE QavsiIcons::Core)
target_include_directories(${module_target}Plugin PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
set_target_properties(${module_target} PROPERTIES EXPORT_NAME Phosphor VERSION ${PROJECT_VERSION} SOVERSION 0.2)
set_target_properties(${module_target}Plugin PROPERTIES EXPORT_NAME PhosphorPlugin)
target_compile_features(${module_target} PUBLIC cxx_std_20)
target_compile_definitions(${module_target} PRIVATE QAVSI_ICONS_PHOSPHOR_FONT_QRC_PATH=":${QAVSI_ICONS_PHOSPHOR_FONT_QRC_PATH}/")
target_link_libraries(${module_target} PUBLIC QavsiIcons::Core PRIVATE Qt6::Quick)
add_library(QavsiIcons::Phosphor ALIAS ${module_target})
include("${PROJECT_SOURCE_DIR}/cmake/InstallQmlModule.cmake")
install(FILES fonts/LICENSE fonts/provenance.json
    DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/QavsiIcons/Phosphor")
