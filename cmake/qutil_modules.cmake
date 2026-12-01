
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
