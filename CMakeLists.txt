cmake_minimum_required(VERSION 3.14)
project(SpaceInvaders CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Raylib 5.0 demande une version de CMake que CMake 4 n'accepte plus
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

include(FetchContent)

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP true
)
FetchContent_MakeAvailable(raylib)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(SpaceInvaders ${SOURCES})

target_include_directories(SpaceInvaders PRIVATE src)

target_link_libraries(SpaceInvaders PRIVATE raylib)

# Copie le dossier assets/ à côté de l'exécutable après chaque compilation
add_custom_command(TARGET SpaceInvaders POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:SpaceInvaders>/assets
)
