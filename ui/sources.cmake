get_filename_component(library_name ${CMAKE_CURRENT_SOURCE_DIR} NAME)
set(objects_name ${library_name}_object)
set(vulkan_name ${library_name}_vulkan)

set(library_src
    include/${library_name}/indexed_vertices.h
    include/${library_name}/linalg.h
    include/${library_name}/moveable.h
    include/${library_name}/shader_info.h
    include/${library_name}/ui.h

    src/ui.cpp
)

# UI
set(object_library_src
    src/ui/matrix.h
    src/ui/moveable.cpp
)

# Vulkan
set(lib_buffer_src
    src/vulkan/buffer/buffer.cpp
    src/vulkan/buffer/buffer.h
    src/vulkan/buffer/index.cpp
    src/vulkan/buffer/index.h
    src/vulkan/buffer/staging.cpp
    src/vulkan/buffer/staging.h
    src/vulkan/buffer/uniform.cpp
    src/vulkan/buffer/uniform.h
    src/vulkan/buffer/vertex.cpp
    src/vulkan/buffer/vertex.h
)

set(lib_command_src
    src/vulkan/command/buffer.cpp
    src/vulkan/command/buffer.h
    src/vulkan/command/pool.cpp
    src/vulkan/command/pool.h
)

set(lib_pipeline_src
    src/vulkan/pipeline/descriptor.cpp
    src/vulkan/pipeline/descriptor.h
    src/vulkan/pipeline/descriptor_set.cpp
    src/vulkan/pipeline/descriptor_set.h
    src/vulkan/pipeline/descriptor_set_layout.cpp
    src/vulkan/pipeline/descriptor_set_layout.h
    src/vulkan/pipeline/pipeline.cpp
    src/vulkan/pipeline/pipeline.h
    src/vulkan/pipeline/render_item.cpp
    src/vulkan/pipeline/render_item.h
    src/vulkan/pipeline/shader.cpp
    src/vulkan/pipeline/shader.h
    src/vulkan/pipeline/shader_module.cpp
    src/vulkan/pipeline/shader_module.h
)

set(vulkan_library_src
    ${lib_buffer_src}
    ${lib_command_src}
    ${lib_pipeline_src}
    src/vulkan/queue/fence.cpp
    src/vulkan/queue/fence.h
    src/vulkan/queue/queue.cpp
    src/vulkan/queue/queue.h
    src/vulkan/queue/semaphore.cpp
    src/vulkan/queue/semaphore.h

    src/vulkan/render/frame.cpp
    src/vulkan/render/frame.h
    src/vulkan/render/render_pass.cpp
    src/vulkan/render/render_pass.h
    src/vulkan/render/swap_chain.cpp
    src/vulkan/render/swap_chain.h

    src/vulkan/device.cpp
    src/vulkan/device.h
    src/vulkan/utils.h

    src/renderer.cpp
    src/renderer.h
    src/ui.h
)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${object_library_src} ${vulkan_library_src})

# Trick to show the file sources.cmake in the IDE
list(APPEND library_src sources.cmake)
set_source_files_properties(sources.cmake PROPERTIES HEADER_FILE_ONLY TRUE)
