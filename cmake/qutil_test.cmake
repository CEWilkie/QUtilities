
function ( create_test_program test_target test_source_directory )
    set( modules ${ARGN} )

    foreach ( module IN LISTS modules )
        file( GLOB module_test_content CONFIGURE_DEPENDS
                ${test_source_directory}/${module}/*.cpp
                ${test_source_directory}/${module}.cpp
        )

        if ( NOT module_test_content )
            message( AUTHOR_WARNING
                    " Utility '${module}' test suite cannot be built:\n"
                    " - ${test_source_directory}/${module} has no suitable test implementation"
            )
        else ()
            list( APPEND test_content ${module_test_content} )
        endif ()
    endforeach ()

    add_executable( ${test_target} ${test_content} ${test_source_directory}/main.cpp )
    target_link_libraries( ${test_target} PRIVATE ${modules} )
endfunction ()