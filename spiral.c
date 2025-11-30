// spiral_final.c - Perfect expanding spiral (exactly like your image)
// gcc spiral_final.c -o spiral `sdl2-config --cflags --libs` -lm

#include <SDL2/SDL.h>
#include <math.h>

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *win = SDL_CreateWindow("", 0, 0, 0, 0,
        SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_BORDERLESS);

    SDL_Renderer *ren = SDL_CreateRenderer(win, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    int w, h;
    SDL_GetWindowSize(win, &w, &h);

    double rotation = 0.0;
    int running = 1;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e))
            if (e.type == SDL_QUIT ||
               (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
                running = 0;

        // White background
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        SDL_RenderClear(ren);

        // Black spiral
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);

        double cx = w * 0.5;
        double cy = h * 0.5;
        double max_r = fmin(w, h) * 0.49;

        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                double dx = x - cx;
                double dy = y - cy;
                double r = sqrt(dx*dx + dy*dy);
                if (r < 12 || r > max_r) continue;

                double angle = atan2(dy, dx);

                // This is the magic: bands get WIDER as r increases
                double spiral_phase = angle + r * 0.062 - rotation;
                double frequency = 11.0 + r * 0.022;  // increasing frequency = wider bands outward

                double band = spiral_phase * frequency / (2.0 * M_PI);

                if (fmod(band + 1000.0, 2.0) < 1.0)
                    SDL_RenderDrawPoint(ren, x, y);
            }
        }

        SDL_RenderPresent(ren);
        rotation += 0.032;  // silky smooth speed
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
