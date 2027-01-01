cmake_minimum_required(VERSION 4.3)
project(boreal LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Vulkan REQUIRED)

# SDL3
add_subdirectory(thirdparty/SDL3 EXCLUDE_FROM_ALL)

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME}
    PRIVATE
        core/main.cpp
)

target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        SDL_MAIN_USE_CALLBACKS
        VK_NO_PROTOTYPES
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SDL3::SDL3
        Vulkan::Vulkan
)
