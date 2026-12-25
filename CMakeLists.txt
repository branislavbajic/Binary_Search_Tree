cmake_minimum_required(VERSION 3.20...4.2)
project(Binary_Search_Tree)

set(CMAKE_CXX_STANDARD 20)

include(CTest)

include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.5.0
)
FetchContent_MakeAvailable(Catch2)

add_executable(Binary_Search_Tree
        src/main.cpp
        src/bst.h
        src/bst.cpp
)

add_executable(unit_tests
        src/bst.h
        src/bst.cpp
        test/unit_tests.cpp
)

target_link_libraries(unit_tests PRIVATE Catch2::Catch2WithMain)
target_include_directories(unit_tests PRIVATE src)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(unit_tests)
