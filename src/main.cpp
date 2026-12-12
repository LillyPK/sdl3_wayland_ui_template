#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>

namespace {

constexpr int kInitialWindowWidth = 1280;
constexpr int kInitialWindowHeight = 720;

constexpr SDL_Color kBackgroundColor{12, 14, 20, 255};
constexpr SDL_Color kPanelColor{32, 36, 50, 255};
constexpr SDL_Color kPanelBorderColor{62, 70, 96, 255};
constexpr SDL_Color kAccentColor{96, 132, 255, 255};

void log_sdl_error(const char* operation) {
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s failed: %s", operation, SDL_GetError());
}

void render_frame(SDL_Renderer* renderer, int width, int height) {
    SDL_SetRenderDrawColor(renderer, kBackgroundColor.r, kBackgroundColor.g,
                           kBackgroundColor.b, kBackgroundColor.a);
    SDL_RenderClear(renderer);

    const auto output_width = static_cast<float>(width);
    const auto output_height = static_cast<float>(height);

    const float panel_width = std::min(720.0F, output_width * 0.72F);
    const float panel_height = std::min(400.0F, output_height * 0.56F);

    const SDL_FRect panel{
        (output_width - panel_width) * 0.5F,
        (output_height - panel_height) * 0.5F,
        panel_width,
        panel_height,
    };

    SDL_SetRenderDrawColor(renderer, kPanelColor.r, kPanelColor.g, kPanelColor.b, kPanelColor.a);
    SDL_RenderFillRect(renderer, &panel);

    SDL_SetRenderDrawColor(renderer, kPanelBorderColor.r, kPanelBorderColor.g,
                           kPanelBorderColor.b, kPanelBorderColor.a);
    SDL_RenderRect(renderer, &panel);

    const SDL_FRect accent{panel.x, panel.y, panel.w, 6.0F};
    SDL_SetRenderDrawColor(renderer, kAccentColor.r, kAccentColor.g, kAccentColor.b, kAccentColor.a);
    SDL_RenderFillRect(renderer, &accent);

    SDL_RenderPresent(renderer);
}

}  // namespace

int main(int, char*[]) {
    SDL_SetAppMetadata("SDL3 Wayland UI Template", "0.1.0",
                       "com.example.sdl3-wayland-ui-template");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        log_sdl_error("SDL_Init");
        return 1;
    }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!SDL_CreateWindowAndRenderer("SDL3 Wayland UI Template", kInitialWindowWidth,
                                     kInitialWindowHeight,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
                                     &window, &renderer)) {
        log_sdl_error("SDL_CreateWindowAndRenderer");
        SDL_Quit();
        return 1;
    }

    SDL_Log("Using SDL video driver: %s", SDL_GetCurrentVideoDriver());

    if (!SDL_SetRenderVSync(renderer, 1)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Could not enable vsync: %s", SDL_GetError());
    }

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;

                case SDL_EVENT_KEY_DOWN:
                    if (event.key.key == SDLK_ESCAPE) {
                        running = false;
                    } else if (event.key.key == SDLK_F11) {
                        const bool is_fullscreen =
                            (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;
                        SDL_SetWindowFullscreen(window, !is_fullscreen);
                    }
                    break;

                default:
                    break;
            }
        }

        int width = 0;
        int height = 0;
        if (!SDL_GetRenderOutputSize(renderer, &width, &height)) {
            log_sdl_error("SDL_GetRenderOutputSize");
            running = false;
            continue;
        }

        render_frame(renderer, width, height);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
