cmake_minimum_required(VERSION 3.20)
project(gitlite LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(REMOVE_ITEM LIB_SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)

add_library(gitlite_lib ${LIB_SOURCES})
target_include_directories(gitlite_lib PUBLIC include)

find_package(OpenSSL REQUIRED)
target_link_libraries(gitlite_lib PUBLIC OpenSSL::Crypto)

add_executable(gitlite src/main.cpp)
target_link_libraries(gitlite PRIVATE gitlite_lib)

include(FetchContent)
FetchContent_Declare(Catch2
  URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.7.1.zip)
FetchContent_MakeAvailable(Catch2)

enable_testing()
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(gitlite_tests ${TEST_SOURCES})
target_link_libraries(gitlite_tests PRIVATE gitlite_lib Catch2::Catch2WithMain)
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(gitlite_tests)