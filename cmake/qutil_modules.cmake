
function ( all_modules out_modules_list )
    file( GLOB module_directories RELATIVE ${project_include} ${project_include}/* )

    foreach ( module_dir IN LISTS module_directories )
        file( GLOB module_include ${project_include}/${module_dir}/*.h )
        list( LENGTH module_include include_count )

        if ( IS_DIRECTORY ${project_include}/${module_dir} AND NOT include_count EQUAL 0 )
            list( APPEND modules ${module_dir} )
        endif ()
    endforeach ()

    set( excluded_dirs )
    list( REMOVE_ITEM modules ${excluded_dirs} )

    set( ${out_modules_list} ${modules} PARENT_SCOPE )
endfunction ()



function ( assert_qutil_modules_defined out_all_modules out_selected_modules )
    all_modules( all_qutil_modules )

    if ( NOT DEFINED ${out_selected_modules} OR ${out_selected_modules} STREQUAL "all" )
        set( ${out_selected_modules} ${all_qutil_modules} PARENT_SCOPE )
    endif ()

    set( ${out_all_modules} ${all_qutil_modules} PARENT_SCOPE )
endfunction ()