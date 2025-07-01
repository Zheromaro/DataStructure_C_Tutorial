cmake_minimum_required(VERSION 3.10)
project(DATASTRUCTURE VERSION 1.0)

# variables
aux_source_directory(src SRC_FILES)

# add packages, lib, assets
# ----------------------------

# executable
add_executable(${PROJECT_NAME} ${SRC_FILES})

# include && link
target_include_directories(${PROJECT_NAME} PUBLIC include/)