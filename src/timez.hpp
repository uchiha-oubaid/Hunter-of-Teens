#ifndef TIMEZ_H_
#define TIMEZ_H_

#include <SDL2/SDL_timer.h>

class TimeManager {
   public:
       Uint32 lastFrame = SDL_GetTicks();
       Uint32 currentFrame;
       double deltaTime;
};


#endif // !TIMEZ_H_
