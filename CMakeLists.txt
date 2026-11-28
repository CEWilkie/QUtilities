
cmake_minimum_required( VERSION 3.5 )
project( QUtilities LANGUAGES CXX VERSION 0.0.0 )



set( project_root ${CMAKE_CURRENT_SOURCE_DIR} )
set( project_include ${project_root}/include )
set( project_source ${project_root}/source )
message( STATUS "${PROJECT_NAME} root directory is ${project_root}" )



list(APPEND CMAKE_MODULE_PATH ${project_root}/cmake )
include( CMakeParseArguments )
include( GNUInstallDirs)
include( CMakePackageConfigHelpers )
include( common )
include( qutil_modules )
include( qutil_depends )
include( qutil_build )
include( qutil_test )



function( validate_modules out_modules )
    set( requested_modules ${ARGN} )

    while ( requested_modules )
        list( POP_FRONT requested_modules module )

        if ( module IN_LIST validated_modules )
            continue()
        elseif ( module IN_LIST ${PROJECT_NAME}_all_modules )
            list( APPEND validated_modules ${module} )
            if ( DEFINED ${module}_depends )
                list( PREPEND requested_modules ${${module}_depends} )
            endif ()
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



assert_qutil_modules_defined( ${PROJECT_NAME}_all_modules ${PROJECT_NAME}_modules )
validate_modules( validated_modules ${${PROJECT_NAME}_modules} )

if ( NOT DEFINED validated_modules )
    message( FATAL_ERROR
        " Variable ${PROJECT_NAME}_utilities was not defined with any valid utility names:"
        " - Valid modules are: ${${PROJECT_NAME}_all_utilities}"
        " - Use 'all' for all modules"
    )
else ()
    pretty_list( modules_string MODIFIER module_name_mod CONTENT ${validated_modules} )
    message( STATUS "Proceeding with modules:\n\t${modules_string}" )
endif ()

set( ${PROJECT_NAME}_modules ${validated_modules} )



foreach ( module IN LISTS ${PROJECT_NAME}_modules )

    if ( DEFINED ${project_include}/${module}/CMakeLists.txt )
        add_subdirectory( ${project_include}/${module} )
        continue()
    endif ()

    glob_sources_from_directories( module_source ${project_include}/${module} ${project_source}/${module} )

    filter_public_headers( module_headers ${project_include}/${module} ${module_source} )
    to_relative_path( module_headers ${project_include} ${module_headers} )

    set( dummy_file ${CMAKE_BINARY_DIR}/generated/${module}_dummy.cpp )
    create_dummy_for_headers( ${dummy_file} ${module_headers} )

    add_library( ${module} STATIC ${dummy_file} ${module_source} )
    add_library( ${PROJECT_NAME}::${module} ALIAS ${module} )

    set( umbrella_include_dir ${CMAKE_BINARY_DIR}/generated/include )
    create_umbrella_for_headers( ${umbrella_include_dir}/${module}.h ${module_headers} )

    target_include_directories( ${module} PUBLIC
            $<BUILD_INTERFACE:${project_root}/include>
            $<BUILD_INTERFACE:${umbrella_include_dir}>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )

    set_properties( ${module} )

    if ( DEFINED ${module}_depends )
        target_link_libraries( ${module} PUBLIC ${${module}_depends} )
    endif ()

    if ( project_root STREQUAL PROJECT_SOURCE_DIR )
        install( TARGETS ${module}
                EXPORT ${PROJECT_NAME}Targets
                ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
                LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
                RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        )

        install( FILES ${CMAKE_BINARY_DIR}/generated/include/${module}.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} )
        install( DIRECTORY ${project_include}/${module} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} )
    endif ()
endforeach ()



if ( project_root STREQUAL PROJECT_SOURCE_DIR )
    set( cmake_install_dir ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME} )

    install( EXPORT ${PROJECT_NAME}Targets
            NAMESPACE ${PROJECT_NAME}::
            DESTINATION ${cmake_install_dir}
    )

    configure_package_config_file(
            ${project_root}/pkg_config.cmake.in
            ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
            INSTALL_DESTINATION ${cmake_install_dir}
    )

    write_basic_package_version_file(
            ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
            COMPATIBILITY SameMajorVersion
    )

    install( FILES
            ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
            DESTINATION ${cmake_install_dir}
    )
endif ()



if ( NOT DEFINED ${PROJECT_NAME}_run_tests )
    set( ${PROJECT_NAME}_run_tests TRUE )
endif ()

if ( ${${PROJECT_NAME}_run_tests} )
    set( test_framework doctest )
    find_package( ${test_framework} )

    if ( ${test_framework}_FOUND )
        create_tests( ${${PROJECT_NAME}_modules} )
        add_custom_target( execute_tests
                COMMAND $<TARGET_FILE:${PROJECT_NAME}_tests>
                DEPENDS ${${PROJECT_NAME}_modules}
                USES_TERMINAL
                VERBATIM
        )
    else ()
        pretty_list( modules_string CONTENT ${${PROJECT_NAME}_modules} )
        message( WARNING
                " Failed to build and execute module tests:\n"
                " - testing library '${test_framework}' could not be found"
        )
    endif ()
endif ()
