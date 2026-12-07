
cmake_minimum_required( VERSION 3.5 )
project( QUtilities
        VERSION 0.0.0
        LANGUAGES CXX
        DESCRIPTION "Simple and Useful Modular Utilities for C++"
)



set( project_root ${CMAKE_CURRENT_SOURCE_DIR} )
set( project_include ${project_root}/include )
set( project_source ${project_root}/source )
message( STATUS "${PROJECT_NAME} root directory is ${project_root}" )



include( CMakeParseArguments )
include( GNUInstallDirs)
include( CMakePackageConfigHelpers )

list( APPEND CMAKE_MODULE_PATH ${project_root}/cmake )
include( common )
include( qutil_modules )
include( qutil_build )



if ( NOT DEFINED ENV{${PROJECT_NAME}_modules} )
    message( FATAL_ERROR
            "Environment variable '${PROJECT_NAME}_modules' must be defined as a valid list of module names or 'all'"
    )
elseif ( $ENV{${PROJECT_NAME}_modules} STREQUAL "all" )
    get_all_module_names( project_modules )
    set( ${PROJECT_NAME}_modules ${project_modules} )
else ()
    set( ${PROJECT_NAME}_modules $ENV{${PROJECT_NAME}_modules} )
endif ()



validate_modules( validated_modules ${${PROJECT_NAME}_modules} )
if ( NOT DEFINED validated_modules )
    message( FATAL_ERROR
        " Environment variable '${PROJECT_NAME}_modules' must be defined as a valid list of module names or 'all':"
        " - Valid modules are: ${${PROJECT_NAME}_all_utilities}"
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

    set( umbrella_include_dir ${CMAKE_BINARY_DIR}/generated/include )
    create_umbrella_for_headers( ${umbrella_include_dir}/${module}.h ${module_headers} )

    add_library( ${module} STATIC ${dummy_file} ${module_source} )
    add_library( ${PROJECT_NAME}::${module} ALIAS ${module} )

    target_include_directories( ${module} PUBLIC
            $<BUILD_INTERFACE:${project_root}/include>
            $<BUILD_INTERFACE:${umbrella_include_dir}>
            $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )

    set_properties( ${module} )

    get_module_depends( module_depends ${module} )
    target_link_libraries( ${module} PUBLIC ${module_depends} )

    if ( project_root STREQUAL PROJECT_SOURCE_DIR )
        install( TARGETS ${module}
                EXPORT ${PROJECT_NAME}Targets
                ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
                LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
                RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        )

        install( FILES ${CMAKE_BINARY_DIR}/generated/include/${module}.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} )
        install( DIRECTORY ${project_include}/${module} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} PATTERN *.dox EXCLUDE )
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



option( ${PROJECT_NAME}_run_tests "Compile test suites for the selected modules" ON )
if ( ${PROJECT_NAME}_run_tests )
    find_package( doctest )
    set( test_target ${PROJECT_NAME}_tests )
    set( test_modules ${${PROJECT_NAME}_modules} )

    if ( doctest_FOUND )
        include( qutil_test )

        create_test_program( ${test_target} ${project_root}/test ${test_modules} )
        target_link_libraries( ${test_target} PRIVATE doctest::doctest )

        add_custom_target( execute_tests
                COMMAND $<TARGET_FILE:${test_target}>
                DEPENDS ${test_modules}
                USES_TERMINAL
                VERBATIM
        )
    else ()
        pretty_list( modules_string CONTENT ${test_modules} )
        message( WARNING
                " Failed to build and execute module tests for modules ${modules_string}:\n"
                " - testing library 'doctest' could not be found"
        )
    endif ()
endif ()




option( ${PROJECT_NAME}_build_docs "Compile HTML documentation for all modules" ON )
if ( ${PROJECT_NAME}_build_docs )
    find_package( Doxygen )
    set( docs_target ${PROJECT_NAME}_documentation )
    get_all_module_names( docs_modules )

    if ( Doxygen_FOUND )
        include( qutil_docs )

        set( module_dirs ${docs_modules} )
        list( TRANSFORM module_dirs PREPEND ${project_include}/ )
        glob_documentation( doxygen_content ${module_dirs} )

        set( DOXYGEN_USE_MDFILE_AS_MAINPAGE ${project_root}/README.md )
        list( APPEND doxygen_content ${project_root}/README.md )

        set( DOXYGEN_PROJECT_NAME ${PROJECT_NAME} )
        set( DOXYGEN_PROJECT_NUMBER ${PROJECT_VERSION} )
        set( DOXYGEN_PROJECT_BRIEF ${PROJECT_DESCRIPTION} )

        set( DOXYGEN_QUIET YES )
        set( DOXYGEN_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/documentation )

        doxygen_add_docs( ${docs_target} ${doxygen_content} ALL USE_STAMP_FILE )

    else ()
        pretty_list( modules_string CONTENT ${docs_modules} )
        message( WARNING
                " Failed to build Doxygen documentation for modules ${modules_string}:\n"
                " - documentation generation library 'Doxygen' could not be found"
        )
    endif ()

endif ()

