cmake_minimum_required(VERSION 3.10)
cmake_policy(SET CMP0072 NEW)
project(ParticleCollisionOpenGL C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

include_directories(lib/ include/ ${ASSIMP_INCLUDE_DIRS})
set(CGLM_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../cglm")

set(SOURCES
    src/app.c 
    lib/glad/glad.c
    src/utils.c
    src/shader.c
    src/camera.c
    src/texture.c
    src/mesh.c
    src/physics.c
    src/graphics.c
)

add_subdirectory(vendor/cglm EXCLUDE_FROM_ALL)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME}
    ${OPENGL_LIBRARIES}
    glfw 
    cglm
    m
)
