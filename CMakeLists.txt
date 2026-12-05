cmake_minimum_required(VERSION 3.20)
project(Lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

set(SOURCES
    src/product.cpp
    src/customer.cpp
    src/order.cpp
    src/services.cpp
)

add_executable(lab6
    src/main.cpp
    ${SOURCES}
)

target_include_directories(lab6 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_options(lab6 PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)