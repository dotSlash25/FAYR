cmake_minimum_required(VERSION 3.16)

project(Fayr
  VERSION 1.0
  LANGUAGES C
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_subdirectory(external/raylib)

file(GLOB_RECURSE
  MY_SOURCES
  CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_executable("${CMAKE_PROJECT_NAME}")

target_sources("${CMAKE_PROJECT_NAME}" PRIVATE ${MY_SOURCES})

target_link_libraries("${CMAKE_PROJECT_NAME}" PRIVATE
  raylib_static
  m
)

target_include_directories("${CMAKE_PROJECT_NAME}" PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/src/platform"
)

target_include_directories("${CMAKE_PROJECT_NAME}" PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer"
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options("${CMAKE_PROJECT_NAME}" PRIVATE
    -Wall
    -Wextra
    -Wpedantic
  )
endif()
