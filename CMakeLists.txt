
cmake_minimum_required(VERSION 3.25)

project(ECSProj LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ==========================================
# GLFW
# ==========================================

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)

FetchContent_MakeAvailable(glfw)

# ==========================================
# GLAD
# ==========================================

add_library(glad STATIC
    ext/glad/src/gl.c
)

target_include_directories(glad PUBLIC
    ext/glad/include
)

# ==========================================
# OpenGL
# ==========================================

find_package(OpenGL REQUIRED)

# ==========================================
# Game Engine
# ==========================================

add_executable(ECSProj
    main.cpp

    entity/entity.cpp
    application/application.cpp
    scene/scene.cpp
    transform/transform.cpp
    input/input.cpp
    movement_system/movement_system.cpp
    render_system/render_system.cpp
    window/window.cpp

    mesh/mesh.cpp
    mesh/mesh.h

    render_mesh/render_mesh.h

    mesh_manager/mesh_manager.cpp
    mesh_manager/mesh_manager.h

    mesh_resource/mesh_resource.cpp
    mesh_resource/mesh_resource.h

    resource_manager/resource_manager.cpp
    resource_manager/resource_manager.h

    math/mat2.h
    math/vec2.h
    math/mat3.h

    render_system/camera2d.h
)

# ==========================================
# Cache Locality Benchmark
# ==========================================

add_executable(CacheLocalityBenchmark
    experiment/cache-locality.cpp
)

target_include_directories(CacheLocalityBenchmark
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Optimisation for benchmark
if(MSVC)
    target_compile_options(CacheLocalityBenchmark
        PRIVATE
            $<$<CONFIG:Release>:/O2>
    )
else()
    target_compile_options(CacheLocalityBenchmark
        PRIVATE
            $<$<CONFIG:Release>:-O3>
    )
endif()

# ==========================================
# Libraries
# ==========================================

target_link_libraries(ECSProj
    PRIVATE
        glfw
        glad
        OpenGL::GL
)

# ==========================================
# Shader Assets
# ==========================================

set(SHADER_SOURCE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
)

add_custom_command(
    TARGET ECSProj
    POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${SHADER_SOURCE_DIR}"
        "$<TARGET_FILE_DIR:ECSProj>/shaders"

    COMMENT "Copying shader files to build directory"
    VERBATIM
)

# ==========================================
# Visual Studio Debugging
# ==========================================

set_target_properties(ECSProj PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY
        "$<TARGET_FILE_DIR:ECSProj>"
)
