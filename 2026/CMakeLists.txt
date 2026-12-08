cmake_minimum_required(VERSION 3.20)
project(2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(add_aoc_day day_dir)
    get_filename_component(day_name "${day_dir}" NAME)
    if(day_name MATCHES "^[0-9]+$")
        set(target "day${day_name}")
    else()
        set(target "${day_name}")
    endif()

    file(GLOB_RECURSE day_sources CONFIGURE_DEPENDS
        "${day_dir}/*.cpp"
        "${day_dir}/*.cc"
        "${day_dir}/*.cxx"
        "${day_dir}/*.h"
        "${day_dir}/*.hh"
        "${day_dir}/*.hpp"
        "${day_dir}/*.hxx"
    )

    set(day_out_dir "${CMAKE_CURRENT_BINARY_DIR}/${day_name}")

    file(GLOB day_inputs CONFIGURE_DEPENDS
        LIST_DIRECTORIES false
        "${day_dir}/input*"
        "${day_dir}/sample*"
        "${day_dir}/example*"
        "${day_dir}/*.txt"
        "${day_dir}/*.in"
    )
    if(day_sources)
        list(REMOVE_ITEM day_inputs ${day_sources})
    endif()

    set(copied_inputs "")
    foreach(input_file IN LISTS day_inputs)
        get_filename_component(input_name "${input_file}" NAME)
        set(dst "${day_out_dir}/${input_name}")
        add_custom_command(
            OUTPUT "${dst}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${day_out_dir}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${input_file}" "${dst}"
            DEPENDS "${input_file}"
            COMMENT "Copying ${day_name}/${input_name}"
            VERBATIM
        )
        list(APPEND copied_inputs "${dst}")
    endforeach()

    add_executable(${target} ${day_sources} ${copied_inputs})
    target_compile_options(${target} PRIVATE -O3 -march=native)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${day_out_dir}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${day_out_dir}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${day_out_dir}"
        RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${day_out_dir}"
        RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${day_out_dir}"
    )
endfunction()

file(GLOB day_mains CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*/main.cpp")
list(SORT day_mains COMPARE NATURAL)

foreach(main_file IN LISTS day_mains)
    get_filename_component(day_dir "${main_file}" DIRECTORY)
    get_filename_component(day_name "${day_dir}" NAME)
    if(day_name MATCHES "^(\\.|cmake-build-|build$|out$|CMakeFiles$)")
        continue()
    endif()
    add_aoc_day("${day_dir}")
endforeach()
