cmake_minimum_required(VERSION 3.20)
project(lab_06_variant_18 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

function(oop_flags target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(ENABLE_ASAN)
            target_compile_options(${target} PRIVATE -fsanitize=address -fno-omit-frame-pointer)
            target_link_options(${target} PRIVATE -fsanitize=address)
        endif()
    endif()
endfunction()

add_library(lab06_lib
    src/Room.cpp
    src/RoomCriterion.cpp
    src/Campus.cpp
    src/CampusCommands.cpp
    src/CampusQueries.cpp
)
target_include_directories(lab06_lib PUBLIC src)
oop_flags(lab06_lib)
add_executable(lab06_main src/main.cpp)
target_link_libraries(lab06_main PRIVATE lab06_lib)
oop_flags(lab06_main)

include(FetchContent)
FetchContent_Declare(googletest GIT_REPOSITORY https://github.com/google/googletest.git GIT_TAG v1.15.2)
FetchContent_MakeAvailable(googletest)
if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang" AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 21)
    target_compile_options(gtest PRIVATE -Wno-character-conversion)
endif()
enable_testing()
include(GoogleTest)
add_executable(lab06_tests tests/test_variant.cpp)
target_link_libraries(lab06_tests PRIVATE lab06_lib GTest::gtest_main)
oop_flags(lab06_tests)
gtest_discover_tests(lab06_tests)
