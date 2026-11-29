set_project("Boreal")
set_version("0.1.0")

set_languages("cxx20")

add_rules("mode.debug", "mode.release")

target("boreal")
    set_kind("binary")
    add_files("src/*.cpp", "core/window/*.cpp", "rendering/vulkan/*.cpp")

    set_languages("c99", "c++20")
    if is_mode("debug") then
        set_optimize("none")
        set_symbols("debug")
    elseif is_mode("release") then
        set_optimize("fastest")
    end

    -- Engine
    add_includedirs("core", "src", "rendering")

    -- SDL3
    add_includedirs("thirdparty/SDL3/include")
    add_linkdirs("thirdparty/SDL3/lib/x64")
    add_links("SDL3")

    -- GLM
    add_includedirs("thirdparty/glm")

    -- VkBootstrap
    add_includedirs("thirdparty/vk-bootstrap/include")
    add_files("thirdparty/vk-bootstrap/include/VkBootstrap.cpp")

    -- Vulkan
    add_includedirs(os.getenv("VULKAN_SDK") .. "/Include")
    add_linkdirs(os.getenv("VULKAN_SDK") .. "/Lib")
    add_links("vulkan-1")