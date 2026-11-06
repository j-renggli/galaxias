cmake_minimum_required(VERSION 3.18)

project(galaxias)

set(CMAKE_VERBOSE_MAKEFILE ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(
    -g
    -pedantic
    -Wall
    -Werror=switch
    -Wextra
    -Wswitch
    -fPIC
)

include(GenerateExportHeader)

find_package(Catch2 REQUIRED)
find_package(Eigen3 REQUIRED)

add_subdirectory(core)
add_subdirectory(game)
add_subdirectory(math)
add_subdirectory(orbit)
add_subdirectory(shaders)
add_subdirectory(system)
add_subdirectory(ui)

set(library_src
    launcher.cpp
    .clang-format
)

set_source_files_properties(.clang-format PROPERTIES HEADER_FILE_ONLY TRUE)

add_executable(galaxias ${library_src})

set_property(TARGET galaxias PROPERTY COMPILE_WARNING_AS_ERROR ON)

target_link_libraries(galaxias
    game

    math
    orbit
    system
    ui
)

source_group("res" REGULAR_EXPRESSION ".*")
source_group("src" REGULAR_EXPRESSION ".*\\.(cpp|h|inl)")
