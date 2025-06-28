cmake_minimum_required(VERSION 3.15)
project(PhysSimGames)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directory for executables
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/exe)
set(BACKEND_ROOT_ABS "/home/saros/Cpp/headers/")
file(GLOB_RECURSE BACKEND_SOURCES
    "${BACKEND_ROOT_ABS}/*.cpp"
    "${BACKEND_ROOT_ABS}/*.h"
    "${BACKEND_ROOT_ABS}/*.c"
)
add_library(backend_lib STATIC ${BACKEND_SOURCES})
set(VCPKG_INCLUDE_DIR "/home/saros/vcpkg/installed/x64-linux/include")
target_include_directories(backend_lib PUBLIC
    ${BACKEND_ROOT_ABS}
    ${VCPKG_INCLUDE_DIR}
)
#list(APPEND CMAKE_MODULE_PATH "/home/saros/vcpkg/packages/corrade_x64-linux/share/cmake/Corrade/")
#list(APPEND CMAKE_MODULE_PATH "/home/saros/vcpkg/packages/magnum_x64-linux/share/cmake/Magnum/")
#list(APPEND CMAKE_MODULE_PATH "/home/saros/vcpkg/packages/sdl2_x64-linux/share/sdl2/")
#set(SDL2_DIR "/home/saros/vcpkg/packages/sdl2_x64-linux/share/sdl2/")
#set(Magnum_DIR "/home/saros/vcpkg/packages/magnum_x64-linux/share/cmake/Magnum/")
#set(Corrade_DIR "/home/saros/vcpkg/packages/corrade_x64-linux/share/cmake/Corrade/")
set(CMAKE_PREFIX_PATH
    "/home/saros/vcpkg/packages/eigen3_x64-linux/share"
    "/home/saros/vcpkg/packages/spectra_x64-linux/share"
    "/home/saros/vcpkg/packages/sdl2_x64-linux/share"
    "/home/saros/vcpkg/packages/imgui_x64-linux/share/imgui"
    "/home/saros/vcpkg/packages/glad_x64-linux/share"
    "/home/saros/vcpkg/packages/glm_x64-linux/share"
    ${CMAKE_PREFIX_PATH}
)
set(CMAKE_TOOLCHAIN_FILE "/home/saros/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")
find_package(imgui CONFIG REQUIRED)
find_package(SDL2 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Eigen3 CONFIG REQUIRED)
find_package(spectra CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)


set_directory_properties(PROPERTIES CORRADE_USE_PEDANTIC_FLAGS ON)
target_link_libraries(backend_lib PUBLIC
    SDL2::SDL2
    imgui::imgui
    Spectra::Spectra
    Eigen3::Eigen
    OpenGL::GL
    glad::glad
    glm::glm
    ${EXTRA_LIBS}
)
# Find all .cpp files in src
file(GLOB SRC_FILES "${CMAKE_SOURCE_DIR}/src/*.cpp")

# For each .cpp file, create an executable with the same name in exe/
foreach(SRC_FILE ${SRC_FILES})
    get_filename_component(EXE_NAME ${SRC_FILE} NAME_WE)
    add_executable(${EXE_NAME} ${SRC_FILE})
    set_target_properties(${EXE_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${EXECUTABLE_OUTPUT_PATH})
    target_include_directories(${EXE_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/headers
        ${VCPKG_INCLUDE_DIR}
    )
    # Link GLU manually if found by OpenGL
    if (OPENGL_glu_LIBRARY)
        target_link_libraries(${EXE_NAME} PRIVATE backend_lib OpenGL::GL ${OPENGL_glu_LIBRARY})
    else()
        target_link_libraries(${EXE_NAME} PRIVATE backend_lib OpenGL::GL)
    endif()
endforeach()
