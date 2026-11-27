
function ( create_tests test_framework )
    foreach ( module IN LISTS ${PROJECT_NAME}_modules )
        if ( NOT TARGET ${module} )
            continue()
        endif ()

        file( GLOB test_content CONFIGURE_DEPENDS
                ${project_root}/test/${module}/*.cpp
                ${project_root}/test/${module}/*.h
        )

        if ( NOT test_content )
            message( AUTHOR_WARNING
                    " Utility '${module}' test suite cannot be built:\n"
                    " - ${project_root}/test/${module} has no suitable test implementation"
            )
        else ()
            add_executable( ${module}_test ${test_content} )
            target_link_libraries( ${module}_test PRIVATE
                    ${PROJECT_NAME}::${module}
                    ${test_framework}::${test_framework}
            )
        endif ()
    endforeach ()
endfunction ()