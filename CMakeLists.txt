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

include(CTest)

if(BUILD_TESTING)
    find_package(GTest QUIET)

    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
            GIT_SHALLOW TRUE
        )

        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(lab6_tests
        tests/lab6_tests.cpp
        ${SOURCES}
    )

    target_include_directories(lab6_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    )

    target_compile_options(lab6_tests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )

    target_link_libraries(lab6_tests PRIVATE
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(lab6_tests)
endif()