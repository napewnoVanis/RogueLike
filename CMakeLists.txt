cmake_minimum_required(VERSION 4.0)
project(Roguelike)

set(CMAKE_CXX_STANDARD 20)
set(BUILD_SHARED_LIBS OFF)
set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")
find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
file(GLOB SCRIPT_FILES
        "${CMAKE_SOURCE_DIR}/Assets/Scripts/*.cpp"
        "${CMAKE_SOURCE_DIR}/Assets/Scripts/levels_related/*.cpp"
        "${CMAKE_SOURCE_DIR}/Assets/Scripts/Enemies/*.cpp"
        "${CMAKE_SOURCE_DIR}/Assets/Scripts/Items/*.cpp"
)
add_executable(Roguelike main.cpp ${SCRIPT_FILES}
        Assets/Scripts/Items/OneUseItem.cpp
        Assets/Scripts/Items/OneUseItem.h
        Assets/Scripts/Items/GadgetItem.cpp
        Assets/Scripts/Items/GadgetItem.h
        Assets/Scripts/Items/WeaponItem.cpp
        Assets/Scripts/Items/WeaponItem.h
        Assets/Scripts/Enemies/Bully.cpp
        Assets/Scripts/Enemies/Bully.h
        Assets/Scripts/Enemies/Nerd.cpp
        Assets/Scripts/Enemies/Nerd.h
        Assets/Scripts/Enemies/Security.cpp
        Assets/Scripts/Enemies/Security.h)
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
        ${CMAKE_SOURCE_DIR}/Assets/Scripts/Enemies
        ${CMAKE_SOURCE_DIR}/Assets/Scripts/Items
)
target_link_libraries(Roguelike PRIVATE
        raylib
        glfw
        nlohmann_json::nlohmann_json
)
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