#include <SDL2/SDL.h>
#include <SDL2/SDL_timer.h>
#include "game.hpp"
#include "timez.hpp"

Game *game = nullptr;
TimeManager *timeManager = new TimeManager();
SDL_Event e;

void doGameLogic(double delta) {
    game->handleEvents(e);
    game->update(delta);
    game->render();
}

// for frame cap
int main() {
    game = new Game();
    game->init();

    timeManager->lastFrame = SDL_GetTicks();
    timeManager->deltaTime = 0;

    while (game->running) {
        timeManager->currentFrame = SDL_GetTicks();
        timeManager->deltaTime = (timeManager->currentFrame-timeManager->lastFrame)/1000.0;
        timeManager->lastFrame = timeManager->currentFrame;

        if (timeManager->deltaTime > 0.1) {
            timeManager->deltaTime = 0.1;
        }

        doGameLogic(timeManager->deltaTime);

        //int frames = 1/timeManager->deltaTime;

        SDL_Delay(timeManager->deltaTime);
    }
    game->clean();
    return 0;
}
