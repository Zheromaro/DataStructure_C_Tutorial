cmake_minimum_required(VERSION 3.10)
project(DATASTRUCTURE VERSION 1.0)
set(CMAKE_CXX_FLAG "-g")



# add packages, lib, assets
find_package(GTest CONFIG REQUIRED)

# variables
aux_source_directory(src SRC_FILES)
file(GLOB SRC_TESTS "${PROJECT_SOURCE_DIR}/test/*.cpp")

# executable
enable_testing()  
add_executable(
    ${PROJECT_NAME} 
    ${SRC_FILES} 
    ${SRC_TESTS}
)

# include && link
target_include_directories(${PROJECT_NAME} PUBLIC include/)
target_link_libraries(
    ${PROJECT_NAME} PRIVATE 
    GTest::gtest 
    GTest::gtest_main 
    GTest::gmock 
    GTest::gmock_main
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})