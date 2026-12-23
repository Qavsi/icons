# Included by a provider after qt_add_qml_module; reads module_target, extends module_auxiliary_targets.
if(NOT BUILD_SHARED_LIBS AND Qt6_VERSION VERSION_LESS 6.10.1)
    # shortcut: QTBUG-140220 skips static plugin initialization in later engines; remove with Qt < 6.10.1 support.
    # A versioned qmldir makes Qt resolve the static plugin by instance rather than by URI.
    qt_query_qml_module(${module_target} URI provider_uri VERSION provider_version QMLDIR provider_qmldir)
    get_filename_component(provider_output_dir "${provider_qmldir}" DIRECTORY)
    set(compat_dir "${provider_output_dir}/static-plugin")
    function(_qavsi_static_plugin_qmldir directory uri version)
        file(READ "${directory}/qmldir" content)
        file(WRITE "${directory}/static-plugin/qmldir" "${content}")
        string(REGEX REPLACE "\nplugin [^\n]+\n" "\n" content "${content}")
        string(APPEND content "import ${uri} ${version}\n")
        file(WRITE "${directory}/qmldir" "${content}")
    endfunction()
    cmake_language(EVAL CODE
        "cmake_language(DEFER CALL _qavsi_static_plugin_qmldir \"${provider_output_dir}\" \"${provider_uri}\" \"${provider_version}\")")
    set_source_files_properties("${compat_dir}/qmldir" PROPERTIES GENERATED TRUE)
    string(REPLACE "." "/" provider_path "${provider_uri}")
    qt_add_resources(${module_target} "static_plugin_${module_target}_qmldir"
        PREFIX "/qt/qml/${provider_path}.${provider_version}" BASE "${compat_dir}"
        FILES "${compat_dir}/qmldir" OUTPUT_TARGETS compat_targets)
    list(APPEND module_auxiliary_targets ${compat_targets})
endif()
