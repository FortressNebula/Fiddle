cmake_minimum_required(VERSION 3.20)
project(Fiddle C)

set(CMAKE_C_STANDARD 11)
set(
    SOURCES
    src/core/fobject.c
    src/core/engine.c
    src/core/math.c
    src/graphics/shaders.c
    src/graphics/rendering.c
    src/content/renderables.c
)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(CGLM REQUIRED IMPORTED_TARGET cglm)
# add_library(Fiddle STATIC
#     ${SOURCES}
# )
add_executable(Fiddle
    ~/opengl/libs/glad.c
    main.c
    ${SOURCES}
)

target_include_directories(Fiddle PRIVATE "~/opengl/include" "src")
target_link_directories(Fiddle PRIVATE "~/opengl/libs")

target_link_libraries(Fiddle PRIVATE
    glfw
    PkgConfig::CGLM
)