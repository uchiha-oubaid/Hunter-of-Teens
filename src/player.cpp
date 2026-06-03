#include "player.hpp"
#include "mathz.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <cmath>
//#include <cmath>

Player::Player() {}
Player::~Player() {}

void Player::init() {
    Player::x = 50;
    Player::y = 50;
    Player::speed = 50;
}

SDL_Texture *Player::getTexture(SDL_Renderer *rend, const char *filename) {
    SDL_Surface *textSurface = IMG_Load(filename);
    SDL_Texture *text = SDL_CreateTextureFromSurface(rend, textSurface);
    return text;
}

void Player::render(SDL_Renderer *rend, SDL_Rect rect) {
    SDL_RenderFillRect(rend, &rect);
}

/*void Player::jump() {}*/


double f(double value) {
    return value*value;
}


void Player::move(int xFactor, int yFactor, double delta) {
    double targetX = Player::x + (Player::speed * xFactor * 10.0);
    double targetY = Player::y + (Player::speed * yFactor * 10.0);

    double targetedSpeed = delta * 10.0;

    Player::x = lerpz(Player::x, targetX, f(targetedSpeed));
    Player::y = lerpz(Player::y, targetY, f(targetedSpeed));
}
