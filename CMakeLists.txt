cmake_minimum_required(VERSION 3.14)
project(raylib_web_demo C)

set(CMAKE_C_STANDARD 11)

# 通过 FetchContent 拉取 raylib 5.0 源码,CI 无需预装库
include(FetchContent)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.0
)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

add_executable(game src/main.c)
target_link_libraries(game PRIVATE raylib)

if(EMSCRIPTEN)
    # 输出单页 index.html + wasm + js
    set_target_properties(game PROPERTIES OUTPUT_NAME "index" SUFFIX ".html")

    target_compile_definitions(game PRIVATE PLATFORM_WEB)

    target_link_options(game PRIVATE
        "-sUSE_GLFW=3"
        "-sASYNCIFY"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sEXIT_RUNTIME=0"
        "--shell-file=${CMAKE_CURRENT_SOURCE_DIR}/web/index.html"
    )
endif()
