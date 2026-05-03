cmake_minimum_required(VERSION 3.16)
project(Cards VERSION 0.1.5 LANGUAGES CXX C OBJCXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- SDL3 FetchContent ---
include(FetchContent)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG main # Or a specific version like release-3.2.0
)
FetchContent_MakeAvailable(SDL3)

# --- ImGui Setup ---
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/imgui)
file(GLOB IMGUI_SOURCES 
    ${IMGUI_DIR}/imgui.cpp 
    ${IMGUI_DIR}/imgui_draw.cpp 
    ${IMGUI_DIR}/imgui_widgets.cpp 
    ${IMGUI_DIR}/imgui_tables.cpp 
    ${IMGUI_DIR}/imgui_demo.cpp
)

set(IMGUI_BACKEND_SOURCES ${IMGUI_DIR}/imgui_impl_sdl3.cpp)

if(APPLE)
    list(APPEND IMGUI_BACKEND_SOURCES ${IMGUI_DIR}/imgui_impl_metal.mm)
    set(BACKEND_LIBS "-framework Metal -framework MetalKit -framework QuartzCore -framework Foundation -framework Cocoa")
elseif(WIN32)
    list(APPEND IMGUI_BACKEND_SOURCES ${IMGUI_DIR}/imgui_impl_dx11.cpp)
    set(BACKEND_LIBS d3d11 d3dcompiler)
else()
    # Default to OpenGL3 for Linux/Others
    list(APPEND IMGUI_BACKEND_SOURCES ${IMGUI_DIR}/imgui_impl_opengl3.cpp)
    find_package(OpenGL REQUIRED)
    set(BACKEND_LIBS OpenGL::GL)
endif()

add_library(imgui STATIC ${IMGUI_SOURCES} ${IMGUI_BACKEND_SOURCES})
target_include_directories(imgui PUBLIC ${IMGUI_DIR})
target_link_libraries(imgui PUBLIC SDL3::SDL3 ${BACKEND_LIBS})

# --- Main Executable ---
add_executable(Cards src/main.cpp src/Debug.cpp)
if(APPLE)
    set_source_files_properties(src/main.cpp PROPERTIES LANGUAGE OBJCXX)
endif()
target_link_libraries(Cards PRIVATE imgui)
target_include_directories(Cards PRIVATE include src)
