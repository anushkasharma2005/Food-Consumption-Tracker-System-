project(food-tracker)
    cmake_minimum_required(VERSION 3.10)

    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED True)

    include_directories(src)

    file(GLOB_RECURSE SOURCES
        src/*.cpp
        src/models/*.cpp
        src/services/*.cpp
        src/utils/*.cpp
        src/cli/*.cpp
    )

    add_executable(food-tracker ${SOURCES})

    install(TARGETS food-tracker DESTINATION bin)
