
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



function( validate_modules out_modules )
    get_all_module_names( project_modules )

    set( requested_modules ${ARGN} )
    while ( requested_modules )
        list( POP_FRONT requested_modules module )

        if ( module IN_LIST validated_modules )
            continue()
        endif ()

        if ( module IN_LIST project_modules )
            list( APPEND validated_modules ${module} )

            get_module_depends( module_depends ${module} )
            list( PREPEND requested_modules ${module_depends} )
        else ()
            find_package( ${module} QUIET )
            if ( NOT ${module}_FOUND )
                message( WARNING
                        " Utility '${module}' cannot be identified:\n"
                        " - please ensure utility name is present and not excluded from directory: '${project_include}'\n"
                        " - attempt to use 'find_package( ${module} )' has also failed\n"
                        " - unidentified '${module}' will be ignored"
                )
            endif ()
        endif ()

    endwhile ()

    set( ${out_modules} ${validated_modules} PARENT_SCOPE )
endfunction()