#ifndef TIMEZ_H_
#define TIMEZ_H_

#include <SDL2/SDL_stdinc.h>

class TimeManager {
   public:
       double frameDelay = 1000000000.0 / 60.0;
       Uint32 frameStart;
       Uint32 frameEnd;
       int dt;
};


#endif // !TIMEZ_H_
