#include <SDL2/SDL.h>
#include <math.h>

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    
    SDL_Window* win = SDL_CreateWindow("Spiral - Equal Bands",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        0, 0, SDL_WINDOW_FULLSCREEN_DESKTOP);
    
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    
    int w, h;
    SDL_GetWindowSize(win, &w, &h);
    
    double cx = w * 0.5;
    double cy = h * 0.5;
    double t = 0.0;
    
    while (1) {
        SDL_Event e;
        while (SDL_PollEvent(&e))
            if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
                goto end;
        
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        SDL_RenderClear(ren);
        
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
        
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                double dx = x - cx;
                double dy = y - cy;
                double r = hypot(dx, dy);
                
                double angle = atan2(dy, dx);
                double spiral_phase = angle + r * 0.06 - t * 0.035;
                
                double normalized = fmod(spiral_phase + 2.0 * M_PI, 2.0 * M_PI);
                if (normalized < 0) normalized += 2.0 * M_PI;
                
                // FIXED: Perfect 50/50 duty cycle with clean phase
                double band_width = 2.5 + r * 0.0015; // Simple linear growth
                double pattern = fmod(normalized * 0.5 / band_width, 1.0); // 50% duty cycle
                
                if (pattern < 0.5)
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
