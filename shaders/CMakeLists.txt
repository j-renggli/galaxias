include(sources.cmake REQUIRED)

#source_group("shaders" REGULAR_EXPRESSION ".*")

find_package(Vulkan
REQUIRED COMPONENTS
    glslc              # SPIR-V shader compiler
    glslangValidator   # Reference compiler
)

# Print discovered information
message(STATUS "Vulkan version: ${Vulkan_VERSION}")
message(STATUS "Vulkan include: ${Vulkan_INCLUDE_DIRS}")
message(STATUS "Vulkan glslc: ${Vulkan_GLSLC_EXECUTABLE}")
message(STATUS "Vulkan validator: ${Vulkan_GLSLANG_VALIDATOR_EXECUTABLE}")

set(out_dir "${CMAKE_BINARY_DIR}/data/shaders")
set(outputs "")

foreach (file ${frag_shaders})
  set(fin "${CMAKE_CURRENT_SOURCE_DIR}/${file}.frag")
  set(fout "${out_dir}/${file}_frag.spv")
  message(STATUS "In: ${fin}, Out: ${fout}")
  add_custom_command(
    OUTPUT ${fout}
    COMMAND ${Vulkan_GLSLANG_VALIDATOR_EXECUTABLE} --target-env vulkan1.0 ${fin} -o ${fout}
    DEPENDS simple.vert
    VERBATIM
  )
  list(APPEND library_src ${fin})
  list(APPEND outputs ${fout})
endforeach()

foreach (file ${vert_shaders})
  set(fin "${CMAKE_CURRENT_SOURCE_DIR}/${file}.vert")
  set(fout "${out_dir}/${file}_vert.spv")
  message(STATUS "In: ${fin}, Out: ${fout}")
  add_custom_command(
    OUTPUT ${fout}
    COMMAND ${Vulkan_GLSLANG_VALIDATOR_EXECUTABLE} --target-env vulkan1.0 ${fin} -o ${fout}
    DEPENDS simple.vert
    VERBATIM
  )
  list(APPEND library_src ${fin})
  list(APPEND outputs ${fout})
endforeach()

add_custom_target(
  CompileShaders ALL
  COMMENT "Compiling shaders where necessary"
  DEPENDS ${outputs}
  SOURCES ${library_src}
)
