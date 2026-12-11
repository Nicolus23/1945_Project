cmake_minimum_required(VERSION 4.0)
project(1945_Project LANGUAGES C)


file(GLOB_RECURSE SOURCES src/*.c)
add_executable(1945_APP ${SOURCES})
target_include_directories(1945_APP PRIVATE include)


target_link_directories(1945_APP PRIVATE lib)
target_link_libraries(1945_APP PRIVATE raylibdll aiv-collections)

add_custom_command(TARGET 1945_APP POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/lib/raylib.dll 
        ${CMAKE_SOURCE_DIR}/lib/aiv-collections.dll
        $<TARGET_FILE_DIR:1945_APP>
)

add_custom_command(TARGET 1945_APP POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:1945_APP>/resources
)