#include "SDL3/SDL_error.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_log.h"
#include <SDL3/SDL_video.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <vulkan/vulkan.h>

SDL_Window* window = nullptr;
bool done = false;

int main() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());    
        return 1;    
    }

    window = SDL_CreateWindow("Boreal Engine", 1280, 720, SDL_WINDOW_VULKAN); 

    if (window == nullptr) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());

        return 1;
    }

    SDL_Log("Window created successfully");

    SDL_ShowWindow(window);
    SDL_RaiseWindow(window);

    while (!done) {
        SDL_Event event;
        
        while(SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
        }

        // do shit
        
    }
    
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
