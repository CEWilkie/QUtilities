
function ( exclude_detail_headers out_headers )
    set( header_files ${ARGN} )
    list( FILTER header_files EXCLUDE REGEX ".*_detail\.(h|hpp)$" )
    set( ${out_headers} ${header_files} PARENT_SCOPE )
endfunction ()



function ( filter_public_headers out_headers public_include_dir )
    set( header_files ${ARGN} )
    list( FILTER header_files INCLUDE REGEX "${public_include_dir}\/.*\.(h|hpp)$" )
    exclude_detail_headers( header_files ${header_files} )
    set( ${out_headers} ${header_files} PARENT_SCOPE )
endfunction ()



function ( to_relative_path out_paths root_directory )
    set( relative_paths "" )
    set( file_paths ${ARGN} )

    while ( file_paths )
        list( POP_FRONT file_paths file_path )
        file( RELATIVE_PATH relative_path ${root_directory} ${file_path} )
        list( APPEND relative_paths ${relative_path} )
    endwhile ()

    set( ${out_paths} ${relative_paths} PARENT_SCOPE )
endfunction ()



function ( create_dummy_for_headers dummy_file_path )
    set( dummy_content "// CMake generated dummy file, do not modify.\n" )

    foreach ( header IN LISTS ARGN )
        string( APPEND dummy_content "#include \"${header}\"\n" )
    endforeach ()

    file( CONFIGURE OUTPUT ${dummy_file_path} CONTENT "${dummy_content}" )
endfunction ()



function ( create_umbrella_for_headers umbrella_file_path )
    string( REGEX REPLACE ".*\/(.*)\.(h|hpp)$" "\\1" module_name ${umbrella_file_path} )
    string( TOUPPER ${module_name} upper_module_name )
    string( TOUPPER ${PROJECT_NAME} upper_project_name )

    set( header_guard "INCLUDE_${upper_project_name}_${upper_module_name}_H" )
    set( umbrella_content
            "// CMake generated umbrella file, do not modify.\n#ifndef ${header_guard}\n#define ${header_guard}\n\n"
    )

    foreach ( header IN LISTS ARGN )
        string( APPEND umbrella_content "#include \"${header}\"\n" )
    endforeach ()

    string( APPEND umbrella_content "\n#endif //${header_guard}" )
    file( CONFIGURE OUTPUT ${umbrella_file_path} CONTENT "${umbrella_content}" )
endfunction ()



function ( glob_sources_from_directories out_sources )
    set( module_dirs ${ARGN} )
    set( module_source "" )

    foreach ( dir IN LISTS module_dirs )
        file( GLOB dir_content CONFIGURE_DEPENDS ${dir}/*.h ${dir}/*.hpp ${dir}/*.cpp )
        list( APPEND module_source ${dir_content} )
    endforeach ()

    set( ${out_sources} ${module_source} PARENT_SCOPE )
endfunction ()



function ( set_properties module )
    set_target_properties( ${module} PROPERTIES
            LINKER_LANGUAGE CXX
            CMAKE_CXX_STANDARD 17
            CMAKE_CXX_STANDARD_REQUIRED ON
            CMAKE_CXX_EXTENSIONS OFF

            OUTPUT_NAME ${PROJECT_NAME}_${module}
            DEBUG_POSTFIX "d"
    )
endfunction ()