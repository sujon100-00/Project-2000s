// LAWLESS CITY - pipeline test (Step 0)
// Shows a 960x540 screen. Touch/click anywhere: the screen colour changes and a circle follows your finger.
// If you see this on your phone, the APK build pipeline works and we can start porting the real game.
#include <SDL.h>
#include <cmath>

static const int GW = 960, GH = 540;

static void fillCircle(SDL_Renderer* r, int cx, int cy, int rad) {
    for (int dy = -rad; dy <= rad; ++dy) {
        int dx = (int)std::sqrt((double)(rad * rad - dy * dy));
        SDL_RenderDrawLine(r, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
    SDL_Window* win = SDL_CreateWindow("LAWLESS CITY", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                       GW, GH, SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN_DESKTOP);
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_RenderSetLogicalSize(ren, GW, GH);   // same 960x540 game space as the Python version

    bool run = true;
    int px = GW / 2, py = GH / 2, tint = 0;
    Uint32 last = SDL_GetTicks();
    float t = 0;

    while (run) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) run = false;
            if (e.type == SDL_FINGERDOWN || e.type == SDL_FINGERMOTION) {
                px = (int)(e.tfinger.x * GW);
                py = (int)(e.tfinger.y * GH);
                if (e.type == SDL_FINGERDOWN) tint = (tint + 1) % 3;
            }
            if (e.type == SDL_MOUSEBUTTONDOWN) { tint = (tint + 1) % 3; }
            if (e.type == SDL_MOUSEMOTION && (e.motion.state & SDL_BUTTON_LMASK)) { px = e.motion.x; py = e.motion.y; }
        }
        Uint32 now = SDL_GetTicks();
        t += (now - last) / 1000.0f;
        last = now;

        Uint8 bg[3][3] = {{20, 24, 70}, {70, 24, 40}, {24, 70, 40}};
        SDL_SetRenderDrawColor(ren, bg[tint][0], bg[tint][1], bg[tint][2], 255);
        SDL_RenderClear(ren);
        SDL_SetRenderDrawColor(ren, 240, 196, 80, 255);
        fillCircle(ren, px, py, 30 + (int)(6 * std::sin(t * 4)));
        SDL_RenderPresent(ren);
    }
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
