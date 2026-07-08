cmake_minimum_required(VERSION 3.14)

PROJECT (fluxrt)

option(OPTIMIZE_FOR_NATIVE "Build with -march=native" OFF)
option(BUILD_PYTHON_BINDINGS "Build Python bindings" ON)
option(BUILD_BENCHMARKS "Build benchmarks" OFF)

if(OPTIMIZE_FOR_NATIVE)
    include(CheckCXXCompilerFlag)
    CHECK_CXX_COMPILER_FLAG("-march=native" COMPILER_SUPPORTS_MARCH_NATIVE)
    if(COMPILER_SUPPORTS_MARCH_NATIVE)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=native")
    endif()
endif()

set(CMAKE_CXX_STANDARD 14 CACHE STRING "C++ version selection")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++14")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror -Wall -Wno-unused-const-variable -Wno-unused-function")

# DEBUG: Memory corruption
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fstack-protector")

#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -ftime-report")

include_directories(src)
include_directories(external/stb)
include_directories(external/tinyobjloader)
include_directories(external/stlloader)
include_directories(external/cpptoml/include)
include_directories(external/generator)

# Generate a header containing the current git commit hash, regenerated on
# every build so it stays accurate (used by --annotate to label output images).
set(FLUXRT_BUILD_INFO_HEADER ${CMAKE_BINARY_DIR}/generated/build_info.h)
add_custom_target(fluxrt_build_info ALL
    COMMAND ${CMAKE_COMMAND}
        -DSRC_DIR=${CMAKE_SOURCE_DIR}
        -DTEMPLATE_FILE=${CMAKE_SOURCE_DIR}/cmake/build_info.h.in
        -DDST_FILE=${FLUXRT_BUILD_INFO_HEADER}
        -P ${CMAKE_SOURCE_DIR}/cmake/GenerateBuildInfo.cmake
    BYPRODUCTS ${FLUXRT_BUILD_INFO_HEADER}
    COMMENT "Generating build info header"
    )
include_directories(${CMAKE_BINARY_DIR}/generated)

set(SRCS
    src/artifacts.cpp
    src/AmbientOcclusion.cpp
    src/barycentric.cpp
    src/brdf.cpp
    src/camera.cpp
    src/color.cpp
    src/EnvironmentMap.cpp
    src/GradientEnvironmentMap.cpp
    src/LatLonEnvironmentMap.cpp
    src/CubeMapEnvironmentMap.cpp
    src/filesystem.cpp
    src/fresnel.cpp
    src/IESProfile.cpp
    src/image.cpp
    src/integrate.cpp
    src/jacobian.cpp
    src/Logger.cpp
    src/vec2.cpp
    src/vec3.cpp
    src/vec4.cpp
    src/material.cpp
    src/matrix.cpp
    src/optics.cpp
    src/radiometry.cpp
    src/Ray.cpp
    src/Renderer.cpp
    src/rng.cpp
    src/sensor.cpp
    src/slab.cpp
    src/scene.cpp
    src/scene-toml.cpp
    src/texture.cpp
    src/textoverlay.cpp
    src/timer.cpp
    src/Triangle.cpp
    src/TriangleMesh.cpp
    src/TriangleMesh-stl.cpp
    src/TriangleMesh-obj.cpp
    src/TriangleMeshOctree.cpp
    src/TraceableKDTree.cpp
    src/traceable.cpp
    src/ValueRGB.cpp
    src/ValueArray.cpp
    )
ADD_LIBRARY(fluxrt ${SRCS})
add_dependencies(fluxrt fluxrt_build_info)

if(CMAKE_BUILD_TYPE STREQUAL "Coverage")
    target_compile_options(fluxrt PUBLIC --coverage -O0 -g)
    target_link_options(fluxrt PUBLIC --coverage)
endif()

if(BUILD_PYTHON_BINDINGS)
    add_subdirectory(external/pybind11)
    add_subdirectory(bindings/python)
endif(BUILD_PYTHON_BINDINGS)

add_subdirectory(app)

if(BUILD_BENCHMARKS)
	add_subdirectory(benchmarks)
endif(BUILD_BENCHMARKS)

enable_testing()
add_subdirectory(unittests)

add_subdirectory(tests)

