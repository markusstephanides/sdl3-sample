#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

struct App {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* image = nullptr;
    SDL_Texture* text = nullptr;
    float text_w = 0;
    float text_h = 0;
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

    if (app->image) {
        float tw, th;
        SDL_GetTextureSize(app->image, &tw, &th);
        SDL_FRect dst = {10, 10, tw, th};
        SDL_RenderTexture(app->renderer, app->image, nullptr, &dst);
    }

    if (app->text) {
        SDL_FRect dst = {10, 420, app->text_w, app->text_h};
        SDL_RenderTexture(app->renderer, app->text, nullptr, &dst);
    }

    SDL_RenderPresent(app->renderer);
}

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    if (!TTF_Init()) {
        SDL_Log("TTF_Init failed: %s", SDL_GetError());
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
    app.image = IMG_LoadTexture(app.renderer, "assets/sample.jpg");
    if (!app.image) {
        SDL_Log("No sample image loaded (place assets/sample.jpg): %s", SDL_GetError());
    }

    // Try loading a font and rendering some text
    TTF_Font* font = TTF_OpenFont("assets/Roboto.ttf", 32);
    if (font) {
        SDL_Surface* surface = TTF_RenderText_Blended(font, "Hello, SDL3!", 0, {255, 255, 255, 255});
        if (surface) {
            app.text = SDL_CreateTextureFromSurface(app.renderer, surface);
            app.text_w = (float)surface->w;
            app.text_h = (float)surface->h;
            SDL_DestroySurface(surface);
        }
        TTF_CloseFont(font);
    } else {
        SDL_Log("Failed to load font: %s", SDL_GetError());
    }

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop_arg(main_loop, &app, 0, 1);
#else
    while (app.running) {
        main_loop(&app);
    }
#endif

    if (app.text) SDL_DestroyTexture(app.text);
    if (app.image) SDL_DestroyTexture(app.image);
    SDL_DestroyRenderer(app.renderer);
    SDL_DestroyWindow(app.window);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
