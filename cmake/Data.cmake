function(vw_copy_data target)
    add_custom_target(${target}_data
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different ${PROJECT_SOURCE_DIR}/data $<TARGET_FILE_DIR:${target}>/data)
    add_dependencies(${target} ${target}_data)
    # targets share the output dir: copy one after another
    get_property(previous GLOBAL PROPERTY VW_DATA_TARGET)
    if(previous)
        add_dependencies(${target}_data ${previous})
    endif()
    set_property(GLOBAL PROPERTY VW_DATA_TARGET ${target}_data)
endfunction()
