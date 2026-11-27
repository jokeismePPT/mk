#include "SDL.h"
#include <vector>
#include <cstdlib>
#include <cmath>
#include <ctime>

struct Cell { int x, y; };

int main(int argc, char* argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (SDL_CreateWindowAndRenderer(0, 0,
            SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_ALLOW_HIGHDPI,
            &window, &renderer) != 0) return 1;

    int W = 0, H = 0;
    SDL_GetWindowSize(window, &W, &H);
    if (W < 320) W = 720;
    if (H < 320) H = 1280;

    const int CELL = 42;
    const int cols = W / CELL;
    const int rows = H / CELL;

    std::vector<Cell> snake;
    snake.push_back({ cols / 2, rows / 2 });

    Cell food = { cols / 3, rows / 3 };
    int dirX = 1, dirY = 0;
    bool dead = false, running = true;
    Uint32 lastMove = 0;
    const Uint32 MOVE_MS = 160;

    float touchX = 0, touchY = 0;
    srand((unsigned)time(nullptr));

    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            switch (e.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                case SDL_FINGERDOWN:
                    touchX = e.tfinger.x;
                    touchY = e.tfinger.y;
                    if (dead) {
                        dead = false;
                        snake.clear();
                        snake.push_back({ cols / 2, rows / 2 });
                        dirX = 1; dirY = 0;
                        lastMove = SDL_GetTicks();
                    }
                    break;
                case SDL_FINGERUP: {
                    float dx = e.tfinger.x - touchX;
                    float dy = e.tfinger.y - touchY;
                    if (dx * dx + dy * dy > 0.002f) {
                        if (std::fabs(dx) > std::fabs(dy)) { dirX = (dx > 0) ? 1 : -1; dirY = 0; }
                        else { dirY = (dy > 0) ? 1 : -1; dirX = 0; }
                    }
                    break;
                }
                case SDL_KEYDOWN:
                    switch (e.key.keysym.sym) {
                        case SDLK_UP:    dirX = 0;  dirY = -1; break;
                        case SDLK_DOWN:  dirX = 0;  dirY = 1;  break;
                        case SDLK_LEFT:  dirX = -1; dirY = 0;  break;
                        case SDLK_RIGHT: dirX = 1;  dirY = 0;  break;
                    }
                    break;
            }
        }

        Uint32 now = SDL_GetTicks();
        if (!dead && now - lastMove >= MOVE_MS) {
            lastMove = now;
            Cell head = { snake[0].x + dirX, snake[0].y + dirY };
            bool hit = head.x < 0 || head.x >= cols || head.y < 0 || head.y >= rows;
            if (!hit)
                for (auto& s : snake)
                    if (s.x == head.x && s.y == head.y) { hit = true; break; }
            if (hit) {
                dead = true;
            } else {
                snake.insert(snake.begin(), head);
                if (head.x == food.x && head.y == food.y) {
                    food.x = rand() % cols;
                    food.y = rand() % rows;
                } else {
                    snake.pop_back();
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 15, 18, 28, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 230, 70, 70, 255);
        SDL_Rect fr = { food.x * CELL + 2, food.y * CELL + 2, CELL - 4, CELL - 4 };
        SDL_RenderFillRect(renderer, &fr);

        for (size_t i = 0; i < snake.size(); ++i) {
            SDL_SetRenderDrawColor(renderer, 90, 220, 120, 255);
            SDL_Rect r = { snake[i].x * CELL + 1, snake[i].y * CELL + 1, CELL - 2, CELL - 2 };
            SDL_RenderFillRect(renderer, &r);
        }

        if (dead) {
            SDL_SetRenderDrawColor(renderer, 170, 30, 30, 130);
            SDL_Rect all = { 0, 0, W, H };
            SDL_RenderFillRect(renderer, &all);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }

    SDL_Quit();
    return 0;
}
