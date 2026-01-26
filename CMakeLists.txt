cmake_minimum_required(VERSION 4.0)
project(Roguelike)

set(CMAKE_CXX_STANDARD 20)
set(BUILD_SHARED_LIBS OFF)
set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")
find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
file(GLOB SCRIPT_FILES "Assets/Scripts/*.cpp" "Assets/Scripts/levels_related/*.cpp")
add_executable(Roguelike main.cpp ${SCRIPT_FILES}
        Assets/Scripts/Run.cpp
        Assets/Scripts/Run.h
        Assets/Scripts/MainCamera.cpp
        Assets/Scripts/MainCamera.h
        Assets/Scripts/levels_related/Door.cpp
        Assets/Scripts/levels_related/Door.h
        Assets/Scripts/Enemies/Mouse.cpp
        Assets/Scripts/Enemies/Mouse.h
        Assets/Scripts/Weapon.cpp
        Assets/Scripts/Weapon.h
        Assets/Scripts/Enemies/Spider.cpp
        Assets/Scripts/Enemies/Spider.h
        Assets/Scripts/levels_related/LevelMap.cpp
        Assets/Scripts/levels_related/LevelMap.h
        Assets/Scripts/Items/Item.cpp
        Assets/Scripts/Items/Item.h)
if (CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(Roguelike PRIVATE
            -O0 -g3 -fno-omit-frame-pointer
            -fsanitize=address,undefined
            -fno-sanitize-recover=all
    )
    target_link_options(Roguelike PRIVATE
            -fsanitize=address,undefined
    )
endif()
target_include_directories(Roguelike PRIVATE
        ${CMAKE_SOURCE_DIR}/Assets/Scripts
        ${CMAKE_SOURCE_DIR}/Assets/Scripts/levels_related
)
target_link_libraries(Roguelike PRIVATE raylib glfw)

if (WIN32)
    target_link_libraries(Roguelike PRIVATE
            winmm
            gdi32
            opengl32
    )
elseif (UNIX AND NOT APPLE)
    target_link_libraries(Roguelike PRIVATE
            pthread
            dl
            m
            X11
            GL
    )
endif()
set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/Debug"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Build"
)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Assets"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/Assets"
        COMMENT "Copying Assets to build folder..."
)