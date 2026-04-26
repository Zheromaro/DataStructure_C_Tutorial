cmake_minimum_required(VERSION 3.10)
project(DATASTRUCTURE VERSION 1.0)
set(CMAKE_CXX_FLAG "-g")


# add packages, lib, assets
find_package(GTest CONFIG REQUIRED)

# variables
aux_source_directory(src SRC_FILES)

# Create a static library from only src (no test files here)
add_library(${PROJECT_NAME} STATIC ${SRC_FILES})

# include && link
target_include_directories(${PROJECT_NAME} PUBLIC include/)

# ========================
# Testing setup
# ========================

# variables
set(PROJECT_TEST_NAME ${PROJECT_NAME}_test)
file(GLOB SRC_TESTS "${PROJECT_SOURCE_DIR}/test/*.cpp")

# executable
enable_testing()  
add_executable(
    ${PROJECT_TEST_NAME}
    ${SRC_FILES} 
    ${SRC_TESTS}
)

# include && link
target_include_directories(${PROJECT_TEST_NAME} PUBLIC include/)
target_link_libraries(
    ${PROJECT_TEST_NAME} PRIVATE 
    GTest::gtest 
    GTest::gtest_main 
    GTest::gmock 
    GTest::gmock_main
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_TEST_NAME})