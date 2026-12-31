cmake_minimum_required(VERSION 3.16)
project(cgl LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenGL REQUIRED)

# Use GLFW if it's installed, otherwise download and build it
find_package(glfw3 3.3 QUIET)
if(glfw3_FOUND)
    message(STATUS "Using the installed GLFW: ${glfw3_DIR}")
else()
    message(STATUS "GLFW isn't installed, downloading it")
    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    set(BUILD_SHARED_LIBS OFF)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    # X11 works on Wayland too, and building for both needs a lot more packages
    set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(glfw URL https://github.com/glfw/glfw/archive/refs/tags/3.4.tar.gz
        URL_HASH SHA256=c038d34200234d071fae9345bc455e4a8f2f544ab60150765d7704e08f3dac01)
    FetchContent_MakeAvailable(glfw)
endif()

# Put everything directly in the build folder, even with Visual Studio
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}>")

# CGL is only headers. Link to this to use it in another project
add_library(cgl INTERFACE)
target_include_directories(cgl INTERFACE src)
target_link_libraries(cgl INTERFACE glfw OpenGL::GL)
if(APPLE)
    target_compile_definitions(cgl INTERFACE GL_SILENCE_DEPRECATION)
endif()

function(add_cgl_executable name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE cgl)
    if(NOT MSVC)
        target_compile_options(${name} PRIVATE -Wall -Wextra)
    endif()
endfunction()

add_cgl_executable(cgl-demo src/main.cpp)
add_cgl_executable(cgl-test tests/test.cpp)

set(DEMO "" CACHE STRING "The demo that the run target starts")
add_custom_target(run COMMAND cgl-demo ${DEMO} USES_TERMINAL)

enable_testing()
add_test(NAME cgl-test COMMAND cgl-test)
