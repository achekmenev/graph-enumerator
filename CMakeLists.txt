cmake_minimum_required(VERSION 3.14)
project(graph-enumerator VERSION 1.0.0 LANGUAGES CXX)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# List all sources except main.cpp
set(LIB_SOURCES
    src/basics.cpp
    src/GraphEnumerator.cpp
    src/GraphsData.cpp
    src/Graphviz.cpp
    src/Matching.cpp
    src/VertexSymmetry.cpp
)

# Create a static library from the common sources
add_library(graph_enumerator_lib STATIC ${LIB_SOURCES})
target_include_directories(graph_enumerator_lib PUBLIC src)

# Main executable
add_executable(grenum src/main.cpp)
target_link_libraries(grenum PRIVATE graph_enumerator_lib)

# Google Test setup
# https://google.github.io/googletest/quickstart-cmake.html

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)


enable_testing()

# Test executable
add_executable(
    grenumtest
    test/BasicsTest.cpp
    test/GraphEnumeratorTest.cpp
    test/GraphsDataTest.cpp
    test/MatchingTest.cpp
    test/VertSymTest.cpp
)
target_link_libraries(grenumtest
    PRIVATE
        graph_enumerator_lib
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(grenumtest)