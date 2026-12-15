#pragma once
#include "game.hpp"
#include <SDL3/SDL.h>

class Materiau {
public:
    float vitesse = 200.0f;
    float coef = 1.0f;

    SDL_FRect image{ 0, 0, HWindth, WWindth };
    SDL_FRect image2{ HWindth, 0, HWindth, WWindth };

    void deplacer(float delta)
    {
        const float distance = vitesse * delta * coef;

        image.x -= distance;
        image2.x -= distance;

        if (image.x + image.w <= 0) {
            image.x = image2.x + image2.w;
        }

        if (image2.x + image2.w <= 0) {
            image2.x = image.x + image.w;
        }
    }
};