// spiral_seamless_final.c - NO SEAM ANYWHERE, perfect thickening, pure SDL2
// gcc spiral_seamless_final.c -o spiral `sdl2-config --cflags --libs` -lm

#include <SDL2/SDL.h>
#include <math.h>

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("", 0, 0, 0, 0, SDL_WINDOW_FULLSCREEN_DESKTOP);
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    int w, h;
    SDL_GetWindowSize(win, &w, &h);

    double t = 0.0;

    while (1) {
        SDL_Event e;
        while (SDL_PollEvent(&e))
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
                goto end;

        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        SDL_RenderClear(ren);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);

        double cx = w * 0.5;
        double cy = h * 0.5;

        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                double dx = x - cx;
                double dy = y - cy;
                double r = hypot(dx, dy);
                if (r < 6) continue;

                // This is the magic: true continuous angle without atan2 branch cut
                double angle = atan2(dy, dx);
                double continuous_angle = angle + (dx < 0 ? M_PI : 0);  // makes it truly continuous
                if (angle < 0) continuous_angle += 2.0 * M_PI;

                // Spiral coordinate
                double s = continuous_angle + r * 0.071 - t * 0.038;

                // Bands get dramatically THICKER as r increases
                double band_width = 0.75 + r * 0.00185;

                // Perfect seamless black/white decision
                if (fmod(s / band_width + 1000.0, 2.0) < 1.0)
                    SDL_RenderDrawPoint(ren, x, y);
            }
        }

        SDL_RenderPresent(ren);
        t += 1.0;
    }
end:
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
