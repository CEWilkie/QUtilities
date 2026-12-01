
function ( get_all_module_names out_names )
    set( ${out_names}
            enum_type
            error_type
            format_string
    PARENT_SCOPE )
endfunction ()



function ( get_module_depends out_depends module )
    set( error_type_depends enum_type )

    if ( DEFINED ${module}_depends )
        set( ${out_depends} ${${module}_depends} PARENT_SCOPE )
    else ()
        set( ${out_depends} "" PARENT_SCOPE )
    endif ()
endfunction ()



function ( assert_qutil_modules_defined out_all_modules out_selected_modules )
    get_all_module_names( project_modules )

    if ( NOT DEFINED ${out_selected_modules} OR ${out_selected_modules} STREQUAL "all" )
        set( ${out_selected_modules} ${all_qutil_modules} PARENT_SCOPE )
    endif ()

    set( ${out_all_modules} ${all_qutil_modules} PARENT_SCOPE )
endfunction ()