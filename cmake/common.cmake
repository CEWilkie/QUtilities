
function ( pretty_list out_string )
    cmake_parse_arguments( PARSE_ARGV 0 arg "" "MODIFIER" "CONTENT" )

    foreach ( element IN LISTS arg_CONTENT )
        if ( arg_MODIFIER )
            cmake_language( CALL ${arg_MODIFIER} element ${element} )
        endif ()
        string( APPEND element_str "${element}, " )
    endforeach ()

    if ( arg_CONTENT )
        string( LENGTH ${element_str} str_length )
        math( EXPR str_length "${str_length} - 2" )
        string( SUBSTRING ${element_str} 0 ${str_length} element_str )
    endif ()

    set( ${out_string} ${element_str} PARENT_SCOPE )
endfunction ()



function ( module_name_mod out_module_name module )
    if ( NOT ${module} IN_LIST ${PROJECT_NAME}_modules )
        set( ${out_module_name} "(auto) ${module}" PARENT_SCOPE )
    else ()
        set( ${out_module_name} "${module}" PARENT_SCOPE )
    endif ()
endfunction ()