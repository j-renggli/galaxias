get_filename_component(library_name ${CMAKE_CURRENT_SOURCE_DIR} NAME)
set(objects_name ${library_name}_object)

set(library_src
    device.cpp
    device.h
)

set(object_library_src
    buffer/buffer.cpp
    buffer/buffer.h
    buffer/command.cpp
    buffer/command.h
    buffer/command_pool.cpp
    buffer/command_pool.h
    buffer/index.cpp
    buffer/index.h
    buffer/shader.cpp
    buffer/shader.h
    buffer/staging.cpp
    buffer/staging.h
    buffer/vertex.cpp
    buffer/vertex.h

    pipeline/pipeline.cpp
    pipeline/pipeline.h
    pipeline/pipeline_layout.cpp
    pipeline/pipeline_layout.h

    queue/fence.cpp
    queue/fence.h
    queue/queue.cpp
    queue/queue.h
    queue/semaphore.cpp
    queue/semaphore.h

    render/render_pass.cpp
    render/render_pass.h
    render/swap_chain.cpp
    render/swap_chain.h

    utils.h
)

# Trick to show the file sources.cmake in the IDE
list(APPEND library_src sources.cmake)
set_source_files_properties(sources.cmake PROPERTIES HEADER_FILE_ONLY TRUE)
