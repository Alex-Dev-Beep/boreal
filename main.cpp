#define CGLTF_IMPLEMENTATION
#include <SDL3/SDL.h>
#include <VkBootstrap.h>
#include <cgltf.h>
#include <glm/glm.hpp>

#include <iostream>
#include <string_view>

int main() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return 1;
    }

    const glm::vec3 direction{1.0F, 2.0F, 3.0F};
    if (glm::length(direction) <= 0.0F) {
        SDL_Quit();
        return 1;
    }

    constexpr std::string_view minimal_gltf = R"({"asset":{"version":"2.0"},"scene":0,"scenes":[{}]})";
    cgltf_options options{};
    cgltf_data* data = nullptr;
    const auto parse_result = cgltf_parse(
        &options, minimal_gltf.data(), minimal_gltf.size(), &data);
    if (parse_result != cgltf_result_success || data == nullptr) {
        std::cerr << "cgltf could not parse the minimal glTF\n";
        SDL_Quit();
        return 1;
    }
    cgltf_free(data);

    auto instance_result = vkb::InstanceBuilder{}
        .set_app_name("Boreal minimal renderer")
        .require_api_version(1, 1, 0)
        .build();
    if (!instance_result) {
        std::cerr << "vk-bootstrap could not create a Vulkan instance: "
                  << instance_result.error().message() << '\n';
        SDL_Quit();
        return 1;
    }
    vkb::destroy_instance(instance_result.value());

    std::cout << "SDL3, GLM, cgltf, and Vulkan initialized successfully.\n";
    SDL_Quit();
    return 0;
}
