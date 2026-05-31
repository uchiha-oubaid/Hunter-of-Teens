#include <SDL2/SDL.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_timer.h>
#include "game.hpp"
#include "timez.hpp"

Game *game = nullptr;
TimeManager *timeManager = new TimeManager();
SDL_Event e;

void doGameLogic() {
    game->handleEvents(e);
    game->update();
    game->render();
}

// for frame cap
int main() {
    game = new Game();
    game->init();

    while (game->running) {
        timeManager->frameStart = SDL_GetTicks();
        doGameLogic();
        timeManager->dt = SDL_GetTicks() - timeManager->frameStart;
        if (timeManager->dt > timeManager->frameDelay) {
            SDL_Delay(timeManager->dt);
        }
    }
    game->clean();
    return 0;
}
