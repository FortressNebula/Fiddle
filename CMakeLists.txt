cmake_minimum_required(VERSION 3.20)
project(Fiddle C)

set(CMAKE_C_STANDARD 11)
set(
    SOURCES
    src/core/fobject.c
    src/core/engine.c
    src/core/graphics/shaders.c
    src/content/renderables.c
)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
# GLM
include(FetchContent)

FetchContent_Declare(
	glm
	GIT_REPOSITORY	https://github.com/g-truc/glm.git
	GIT_TAG 	0af55ccecd98d4e5a8d1fad7de25ba429d60e863 #refs/tags/1.0.1
)

FetchContent_MakeAvailable(glm)

# add_library(Fiddle STATIC
#     ${SOURCES}
# )
add_executable(Fiddle
    ~/opengl/libs/glad.c
    main.c
    ${SOURCES}
)

target_include_directories(Fiddle PRIVATE "~/opengl/include" "src" )
target_link_directories(Fiddle PRIVATE "~/opengl/libs")

target_link_libraries(Fiddle PRIVATE
    glfw
    glm::glm
)