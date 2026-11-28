
function ( create_tests )
    set( test_dir ${project_root}/test )
    set( modules ${ARGN} )

    foreach ( module IN LISTS modules )
        file( GLOB module_test_content CONFIGURE_DEPENDS ${test_dir}/${module}/*.cpp ${test_dir}/${module}.cpp )
        if ( NOT module_test_content )
            message( AUTHOR_WARNING
                    " Utility '${module}' test suite cannot be built:\n"
                    " - ${project_root}/test/${module} has no suitable test implementation"
            )
        else ()
            list( APPEND test_content ${module_test_content} )
        endif ()
    endforeach ()

    add_executable( ${PROJECT_NAME}_tests ${test_content} ${test_dir}/main.cpp )
    target_link_libraries( ${PROJECT_NAME}_tests PRIVATE ${modules} ${test_framework}::${test_framework} )
endfunction ()