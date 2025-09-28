cmake_minimum_required(VERSION 3.15)
project(PhysVis)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BACKEND_ROOT_ABS "/home/Aero/Documents/projects/physvis/backend/")
file(GLOB_RECURSE BACKEND_SOURCES
    "${BACKEND_ROOT_ABS}/*.cpp"
    "${BACKEND_ROOT_ABS}/*.h"
    "${BACKEND_ROOT_ABS}/*.c"
)
add_library(backend_lib STATIC ${BACKEND_SOURCES})

set(EXTERNALS_DIR_ABS "/home/Aero/Documents/projects/physvis/Externals")
file(GLOB_RECURSE EXTERNALS_SOURCES
    "${EXTERNALS_DIR_ABS}/*.cpp"
    "${EXTERNALS_DIR_ABS}/*.h"
    "${EXTERNALS_DIR_ABS}/*.c"
)
add_library(externals_lib STATIC ${EXTERNALS_SOURCES})

set(VCPKG_INCLUDE_DIR "/home/Aero/vcpkg/installed/x64-linux/include")

target_include_directories(backend_lib PUBLIC
    ${BACKEND_ROOT_ABS}
    ${EXTERNALS_DIR_ABS}#might(acc, will) need externals in my backends
    ${VCPKG_INCLUDE_DIR}#Consider removing if redundant, as vcpkg packages handle includes
)
target_include_directories(externals_lib PUBLIC
    ${EXTERNALS_DIR_ABS}
    ${VCPKG_INCLUDE_DIR}
)
target_include_directories(backend_lib PUBLIC
    $<TARGET_PROPERTY:glad::glad,INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(backend_lib PUBLIC IMGUI_IMPL_OPENGL_LOADER_GLAD)

set(CMAKE_PREFIX_PATH
    "/home/Aero/vcpkg/packages/imgui_x64-linux/share"
    # "/home/Aero/vcpkg/packages/spectra_x64-linux/share"
    "/home/Aero/vcpkg/packages/sdl3_x64-linux/share"
    "/home/Aero/vcpkg/packages/imgui_x64-linux/share"
    "/home/Aero/vcpkg/packages/glad_x64-linux/share"
    "/home/Aero/vcpkg/packages/glm_x64-linux/share"
    ${CMAKE_PREFIX_PATH}
)
set(CMAKE_TOOLCHAIN_FILE "/home/Aero/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")

find_package(imgui CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
# find_package(Eigen3 CONFIG REQUIRED)
# find_package(spectra CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

set_directory_properties(PROPERTIES CORRADE_USE_PEDANTIC_FLAGS ON)

target_link_libraries(backend_lib PUBLIC
    SDL3::SDL3
    imgui::imgui
    # # Spectra::Spectra
    # Eigen3::Eigen
    OpenGL::GL
    glad::glad
    glm::glm
    ${EXTRA_LIBS}
)
target_link_libraries(externals_lib PUBLIC
    SDL3::SDL3
    imgui::imgui
    # # Spectra::Spectra
    # Eigen3::Eigen
    OpenGL::GL
    glad::glad
    glm::glm
    ${EXTRA_LIBS}
)
set(EXE_OUT_PATH /home/Aero/Documents/projects/physvis/exe)
# Find all .cpp files in src
file(GLOB SRC_FILES "${CMAKE_SOURCE_DIR}/src/*.cpp")

# For each .cpp file, create an executable with the same name in exe/
foreach(SRC_FILE ${SRC_FILES})
    get_filename_component(EXE_NAME ${SRC_FILE} NAME_WE)
    add_executable(${EXE_NAME} ${SRC_FILE})
    set_target_properties(${EXE_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_DEBUG   ${EXE_OUT_PATH}/debug
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${EXE_OUT_PATH}/release
    )
    target_link_libraries(${EXE_NAME} PRIVATE backend_lib externals_lib ${OPENGL_glu_LIBRARY})
endforeach()
