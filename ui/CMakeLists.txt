include(sources.cmake REQUIRED)

add_library(${objects_name} OBJECT ${object_library_src})
add_library(${vulkan_name}
OBJECT
    ${vulkan_library_src}
    $<TARGET_OBJECTS:${objects_name}>
)
add_library(${library_name}
SHARED
    ${library_src}
    $<TARGET_OBJECTS:${objects_name}>
    $<TARGET_OBJECTS:${vulkan_name}>
)

source_group("res" REGULAR_EXPRESSION ".*")
source_group("src" REGULAR_EXPRESSION ".*\\.(cpp|h|inl)")
source_group("include" REGULAR_EXPRESSION "include/${library_name}/.*")

generate_export_header(${library_name} EXPORT_FILE_NAME ${CMAKE_BINARY_DIR}/${library_name}_export.h)

target_include_directories(${objects_name}
PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/${library_name}/include>
#PRIVATE
#    $<TARGET_PROPERTY:math,INTERFACE_INCLUDE_DIRECTORIES>
)

target_include_directories(${vulkan_name}
PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/${library_name}/include>
)

target_include_directories(${library_name} PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/${library_name}/include>
    $<INSTALL_INTERFACE:include>
)

find_package(Qt6 REQUIRED COMPONENTS Gui Widgets)


target_link_libraries(${library_name}
PUBLIC
    core
    math
    Qt6::Gui
    Qt6::Widgets
    vulkan
PRIVATE
)
#target_link_libraries(mytarget PRIVATE Qt6::Gui)

target_link_libraries(${objects_name}
PUBLIC
    core
)

target_link_libraries(${vulkan_name}
PUBLIC
    core
    orbit
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    vulkan
PRIVATE
)

add_subdirectory(test)
