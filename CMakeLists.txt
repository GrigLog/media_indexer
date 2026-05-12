cmake_minimum_required(VERSION 3.20)

project(media_indexer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(media_indexer
    src/AppConfig.cpp
    src/Application.cpp
    src/HttpServer.cpp
    src/MediaFiles.cpp
    src/MediaScanner.cpp
    src/MediaType.cpp
    src/SharedMediaState.cpp
    src/UniqueFd.cpp
    src/main.cpp
)

target_include_directories(media_indexer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(media_indexer SYSTEM PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(media_indexer PRIVATE
    Threads::Threads
)

if (MSVC)
    target_compile_options(media_indexer PRIVATE /W4 /permissive-)
else()
    target_compile_options(media_indexer PRIVATE -Wall -Wextra -Wpedantic)
endif ()
