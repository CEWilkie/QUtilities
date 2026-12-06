
function ( glob_documentation out_content )
    set( directories ${ARGN} )

    set( docs_content "" )
    foreach ( directory IN LISTS directories )
        file( GLOB directory_content ${directory}/*.h ${directory}/*.hpp ${directory}/*.dox )
        exclude_detail_headers( directory_content ${directory_content} )
        list( APPEND docs_content ${directory_content} )
    endforeach ()

    set( ${out_content} ${docs_content} PARENT_SCOPE )
endfunction ()