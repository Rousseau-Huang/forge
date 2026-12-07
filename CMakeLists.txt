cmake_minimum_required(VERSION 3.20) 

project(Forge
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(forge 
    src/main.cpp
    src/cli.cpp
    src/commands.cpp
    src/output.cpp
)

install(TARGETS forge
    RUNTIME DESTINATION bin
)

target_include_directories(forge
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)