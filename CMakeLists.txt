
cmake_minimum_required(VERSION 3.25)
project(boreal_renderer LANGUAGES C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT WIN32 OR NOT CMAKE_CXX_COMPILER_TARGET MATCHES "windows-msvc")
  message(FATAL_ERROR "This starter targets Windows with the MSVC ABI and Windows SDK, using clang/clang++ as the compiler.")
endif()

set(BOREAL_WINDOWS_KITS "C:/Program Files (x86)/Windows Kits/10" CACHE PATH "Windows 10/11 SDK root")

file(GLOB _sdk_versions LIST_DIRECTORIES true "${BOREAL_WINDOWS_KITS}/Include/*")
list(FILTER _sdk_versions INCLUDE REGEX "/[0-9]+\\.[0-9.]+$")
list(SORT _sdk_versions)
list(REVERSE _sdk_versions)

if(NOT DEFINED BOREAL_WINDOWS_SDK_VERSION)
  list(GET _sdk_versions 0 _sdk_latest)
  get_filename_component(BOREAL_WINDOWS_SDK_VERSION "${_sdk_latest}" NAME)
endif()

set(BOREAL_WINDOWS_SDK_INCLUDE "${BOREAL_WINDOWS_KITS}/Include/${BOREAL_WINDOWS_SDK_VERSION}")
set(BOREAL_WINDOWS_SDK_LIB "${BOREAL_WINDOWS_KITS}/Lib/${BOREAL_WINDOWS_SDK_VERSION}")

set(BOREAL_MSVC_STL_ROOT "" CACHE PATH "MSVC toolset root containing include/ and lib/x64/")

if(NOT BOREAL_MSVC_STL_ROOT)
  file(GLOB _msvc_roots LIST_DIRECTORIES true
    "C:/Program Files/Microsoft Visual Studio/*/BuildTools/VC/Tools/MSVC/*"
    "C:/Program Files/Microsoft Visual Studio/*/Community/VC/Tools/MSVC/*"
    "C:/Program Files/Microsoft Visual Studio/*/Professional/VC/Tools/MSVC/*"
    "C:/Program Files/Microsoft Visual Studio/*/Enterprise/VC/Tools/MSVC/*"
    "C:/Program Files (x86)/Microsoft Visual Studio/*/BuildTools/VC/Tools/MSVC/*"
    "C:/Program Files (x86)/Microsoft Visual Studio/*/Community/VC/Tools/MSVC/*"
    "C:/Program Files (x86)/Microsoft Visual Studio/*/Professional/VC/Tools/MSVC/*"
    "C:/Program Files (x86)/Microsoft Visual Studio/*/Enterprise/VC/Tools/MSVC/*"
  )

  list(SORT _msvc_roots)
  list(REVERSE _msvc_roots)

  foreach(_root IN LISTS _msvc_roots)
    if(EXISTS "${_root}/include/vector" AND EXISTS "${_root}/lib/x64")
      set(BOREAL_MSVC_STL_ROOT "${_root}")
      break()
    endif()
  endforeach()
endif()

if(NOT EXISTS "${BOREAL_MSVC_STL_ROOT}/include/vector")
  message(FATAL_ERROR "MSVC STL headers not found. Install Visual Studio Build Tools 'Desktop development with C++', or set BOREAL_MSVC_STL_ROOT.")
endif()

if(NOT EXISTS "${BOREAL_WINDOWS_SDK_INCLUDE}/um/Windows.h")
  message(FATAL_ERROR "Windows SDK headers not found under ${BOREAL_WINDOWS_SDK_INCLUDE}. Set BOREAL_WINDOWS_KITS / BOREAL_WINDOWS_SDK_VERSION.")
endif()

# Vulkan SDK
set(VULKAN_SDK "$ENV{VULKAN_SDK}" CACHE PATH "Vulkan SDK root")

if(NOT EXISTS "${VULKAN_SDK}/Include/vulkan/vulkan.h")
  message(FATAL_ERROR "Vulkan SDK not found. Install the LunarG Vulkan SDK and set VULKAN_SDK.")
endif()

find_package(Vulkan REQUIRED)

# Include directories
include_directories(
  SYSTEM
  "${BOREAL_MSVC_STL_ROOT}/include"
  "${BOREAL_WINDOWS_SDK_INCLUDE}/ucrt"
  "${BOREAL_WINDOWS_SDK_INCLUDE}/shared"
  "${BOREAL_WINDOWS_SDK_INCLUDE}/um"
  "${BOREAL_WINDOWS_SDK_INCLUDE}/winrt"
  "${VULKAN_SDK}/Include"

  "${CMAKE_SOURCE_DIR}/core/app"
  "${CMAKE_SOURCE_DIR}/core/main"
  "${CMAKE_SOURCE_DIR}/window"
  "${CMAKE_SOURCE_DIR}/rendering"
  "${CMAKE_SOURCE_DIR}/thirdparty/vma"
)

# Link directories
link_directories(
  "${BOREAL_MSVC_STL_ROOT}/lib/x64"
  "${BOREAL_WINDOWS_SDK_LIB}/ucrt/x64"
  "${BOREAL_WINDOWS_SDK_LIB}/um/x64"
)

# SDL3
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_ASSEMBLY OFF CACHE BOOL "" FORCE)
set(SDL_MMX OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(thirdparty/SDL EXCLUDE_FROM_ALL)

# SDL GameInput header search must precede the Windows SDK header.
target_compile_options(SDL3-shared PRIVATE
  -iquote "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/SDL/src/core/windows/gameinput"
)

# GLM
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(thirdparty/glm EXCLUDE_FROM_ALL)

# cgltf
add_library(cgltf INTERFACE)

target_include_directories(cgltf INTERFACE
  "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/cgltf"
)

# Executable
add_executable(boreal_renderer
  core/main/main.cpp
  core/app/app.hpp

  window/window.hpp
  window/window.cpp

  rendering/instance.hpp
  rendering/instance.cpp

  rendering/validation_layers.hpp
  rendering/validation_layers.cpp
  rendering/physical_device.hpp
  rendering/physical_device.cpp
  rendering/device.cpp
  rendering/device.hpp
  rendering/surface.hpp
  rendering/surface.cpp
)

# Compiler options
target_compile_options(boreal_renderer PRIVATE
  $<$<COMPILE_LANGUAGE:C>:-fuse-ld=lld>
  $<$<COMPILE_LANGUAGE:CXX>:-fuse-ld=lld>
)

target_link_options(boreal_renderer PRIVATE
  -fuse-ld=lld
)

# Link libraries
target_link_libraries(boreal_renderer PRIVATE
  SDL3::SDL3-shared
  glm::glm
  cgltf
  Vulkan::Vulkan
)

# Copy SDL3.dll
add_custom_command(TARGET boreal_renderer POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:SDL3::SDL3-shared>
    $<TARGET_FILE_DIR:boreal_renderer>
)
