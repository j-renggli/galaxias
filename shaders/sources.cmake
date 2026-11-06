get_filename_component(library_name ${CMAKE_CURRENT_SOURCE_DIR} NAME)
set(objects_name ${library_name}_object)

set(frag_shaders
    simple
)

set(vert_shaders
    simple
)

# Trick to show the file sources.cmake in the IDE
set(library_src sources.cmake)
set_source_files_properties(sources.cmake PROPERTIES HEADER_FILE_ONLY TRUE)
