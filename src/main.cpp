#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

struct App {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* texture = nullptr;
    bool running = true;
};

void main_loop(void* arg) {
    auto* app = static_cast<App*>(arg);

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            app->running = false;
        }
        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
            app->running = false;
        }
    }

    SDL_SetRenderDrawColor(app->renderer, 30, 30, 40, 255);
    SDL_RenderClear(app->renderer);

    if (app->texture) {
        float tw, th;
        SDL_GetTextureSize(app->texture, &tw, &th);
        SDL_FRect dst = {10, 10, tw, th};
        SDL_RenderTexture(app->renderer, app->texture, nullptr, &dst);
    }

    SDL_RenderPresent(app->renderer);
}

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    App app;

    app.window = SDL_CreateWindow("SDL3 Sample", 800, 600, 0);
    if (!app.window) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return 1;
    }

    app.renderer = SDL_CreateRenderer(app.window, nullptr);
    if (!app.renderer) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return 1;
    }

    // Try loading a sample image (optional - won't crash if missing)
    app.texture = IMG_LoadTexture(app.renderer, "assets/sample.jpg");
    if (!app.texture) {
        SDL_Log("No sample image loaded (place assets/sample.jpg): %s", SDL_GetError());
    }

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop_arg(main_loop, &app, 0, 1);
#else
    while (app.running) {
        main_loop(&app);
    }
#endif

    if (app.texture) SDL_DestroyTexture(app.texture);
    SDL_DestroyRenderer(app.renderer);
    SDL_DestroyWindow(app.window);
    SDL_Quit();
    return 0;
}
