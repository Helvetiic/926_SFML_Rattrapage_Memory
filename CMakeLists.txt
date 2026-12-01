cmake_minimum_required(VERSION 3.28)  # minimum required by SFML 3.1

# Applies the vcpkg toolchain when VCPKG_ROOT is set and no toolchain was given.
# CLion sets it from its Vcpkg panel; this guard covers the command line.
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
      CACHE STRING "vcpkg toolchain")
endif()

project(926_SFML_Rattrapage_Memory CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/utf-8)
endif()

find_package(SFML 3 COMPONENTS Graphics REQUIRED)

# Copies the target's data/ folder next to its executable.
function(copy_data target)
  add_custom_command(TARGET ${target} POST_BUILD
          COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/data" "$<TARGET_FILE_DIR:${target}>/data")
endfunction()

add_subdirectory(memory)
