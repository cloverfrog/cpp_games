cmake_minimum_required(VERSION 3.10)
project(HollowKatana)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wconversion -Wpedantic)

add_library(easyx STATIC IMPORTED)
set_target_properties(easyx PROPERTIES
    IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/third_party/easyx/lib64/libeasyx.a
    INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_SOURCE_DIR}/third_party/easyx/include
)

include_directories(src)

add_executable(HollowKatana
    src/main.cpp

    # src/character/character.cpp
    # src/character/enemy.cpp
    # src/character/player.cpp

    # src/item/barb.cpp
    # src/item/sword.cpp

    # src/manager/bullet_time_manager.cpp
    # src/manager/character_manager.cpp
    # src/manager/collision_manager.cpp
    # src/manager/resources_manager.cpp

    # src/state_machine/state_machine.cpp
    # src/state_machine/state_node/enemy_state_node.cpp
    # src/state_machine/state_node/player_state_nodes.cpp
)

target_link_libraries(HollowKatana
    PRIVATE 
        easyx
        winmm
        msimg32
)

# Copy resources to the output directory after building
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/resources"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/resources"
)
