cmake_minimum_required(VERSION 3.20)
project(Roguelike)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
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

add_executable(Roguelike
        main.cpp
        ${SCRIPT_FILES}
        Assets/Scripts/Items/OneUseItem.cpp
        Assets/Scripts/Items/GadgetItem.cpp
        Assets/Scripts/Items/WeaponItem.cpp
        Assets/Scripts/Enemies/Bully.cpp
        Assets/Scripts/Enemies/Nerd.cpp
        Assets/Scripts/Enemies/Security.cpp
        Assets/Scripts/Enemies/Healer.cpp
        Assets/Scripts/Enemies/OldStudent.cpp
        Assets/Scripts/Enemies/PhysicTeacher.cpp
        Assets/Scripts/Enemies/YoungStudent.cpp
        Assets/Scripts/Enemies/PETeacher.cpp
        Assets/Scripts/Enemies/Slingshoter.cpp
        Assets/Scripts/Enemies/Ghost.cpp
        Assets/Scripts/Enemies/PhoneGuy.cpp
        Assets/Scripts/Enemies/DutyPair.cpp
        Assets/Scripts/Enemies/Solider.cpp
        Assets/Scripts/Enemies/HELICOPTER.cpp
        Assets/Scripts/levels_related/Key.cpp
        Assets/Scripts/levels_related/Stairs.cpp
)

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(Roguelike PRIVATE
            $<$<CONFIG:Debug>:-O0 -g3 -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all>
            $<$<CONFIG:Release>:-O3>
    )
    target_link_options(Roguelike PRIVATE
            $<$<CONFIG:Debug>:-fsanitize=address,undefined>
    )
endif()
if (MINGW)
    target_link_options(Roguelike PRIVATE -static -static-libgcc -static-libstdc++)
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
    target_link_libraries(Roguelike PRIVATE winmm gdi32 opengl32)
elseif (UNIX AND NOT APPLE)
    target_link_libraries(Roguelike PRIVATE pthread dl m X11 GL)
endif()

set_target_properties(Roguelike PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/Debug"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release"
)

add_custom_command(TARGET Roguelike POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:Roguelike>/Assets"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Assets/Sprites"
        "$<TARGET_FILE_DIR:Roguelike>/Assets/Sprites"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/Assets/Items.json"
        "$<TARGET_FILE_DIR:Roguelike>/Assets/Items.json"
        COMMENT "Copying Assets/Sprites and Assets/Items.json next to the executable..."
)
