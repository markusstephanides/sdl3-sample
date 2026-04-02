cmake_minimum_required(VERSION 3.25)
project(sdl3-sample LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# CPM
include(cmake/CPM.cmake)

# Emscripten doesn't support shared libs
if(EMSCRIPTEN)
    set(SDL_LIB_SHARED OFF)
    set(SDL_LIB_STATIC ON)
    set(SDLIMAGE_SHARED_LIBS OFF)
    set(SDLTTF_SHARED_LIBS OFF)
else()
    set(SDL_LIB_SHARED ON)
    set(SDL_LIB_STATIC OFF)
    set(SDLIMAGE_SHARED_LIBS ON)
    set(SDLTTF_SHARED_LIBS ON)
endif()

# SDL3
CPMAddPackage(
    NAME SDL3
    GITHUB_REPOSITORY libsdl-org/SDL
    GIT_TAG main
    OPTIONS
        "SDL_SHARED ${SDL_LIB_SHARED}"
        "SDL_STATIC ${SDL_LIB_STATIC}"
)

# SDL3_image
CPMAddPackage(
    NAME SDL3_image
    GITHUB_REPOSITORY libsdl-org/SDL_image
    GIT_TAG main
    OPTIONS
        "BUILD_SHARED_LIBS ${SDLIMAGE_SHARED_LIBS}"
        "SDLIMAGE_VENDORED ON"
        "SDLIMAGE_PNG ON"
        "SDLIMAGE_JPG ON"
        "SDLIMAGE_AVIF OFF"
        "SDLIMAGE_JXL OFF"
        "SDLIMAGE_TIF OFF"
        "SDLIMAGE_WEBP OFF"
)

# SDL3_ttf
CPMAddPackage(
    NAME SDL3_ttf
    GITHUB_REPOSITORY libsdl-org/SDL_ttf
    GIT_TAG main
    OPTIONS
        "BUILD_SHARED_LIBS ${SDLTTF_SHARED_LIBS}"
        "SDLTTF_VENDORED ON"
        "SDLTTF_HARFBUZZ OFF"
        "SDLTTF_SAMPLES OFF"
)

add_executable(${PROJECT_NAME} src/main.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_ttf::SDL3_ttf
)

# Copy assets next to executable
if(NOT EMSCRIPTEN)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
    )
endif()

# Copy DLLs next to executable on Windows
if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3-shared>
            $<TARGET_FILE:SDL3_image-shared>
            $<TARGET_FILE:SDL3_ttf-shared>
            $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()

if(EMSCRIPTEN)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_NAME "index"
        SUFFIX ".html"
    )
    target_link_options(${PROJECT_NAME} PRIVATE
        -sUSE_SDL=0
        -sALLOW_MEMORY_GROWTH=1
        --shell-file ${CMAKE_SOURCE_DIR}/shell.html
    )
    # Preload assets if directory is not empty
    file(GLOB ASSET_FILES "${CMAKE_SOURCE_DIR}/assets/*")
    if(ASSET_FILES)
        target_link_options(${PROJECT_NAME} PRIVATE
            --preload-file ${CMAKE_SOURCE_DIR}/assets@/assets
        )
    endif()
endif()
