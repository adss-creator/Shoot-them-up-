#include "game.hpp"
#include <SDL3/SDL_main.h>
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>
#include <cmath>
#include <iostream>
#include "player.hpp"

int main(int, char**) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    if (!fenetre) {
        SDL_Log("Erreur fenÃªtre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    if (!rendu) {
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    constexpr float vitesse = 2000.0f;
    Uint64 precedent = SDL_GetTicksNS();

    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }
        }
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float delta = (maintenant - precedent) / 1e9f;
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        float dx = touches[SDL_SCANCODE_LEFT] - touches[SDL_SCANCODE_RIGHT];
        const float longueur = std::sqrt(dx * dx);
        if (longueur > 0.0f) {
            fond_mer.x += dx / longueur * vitesse * delta * 0.1f;
            crevette.x += dx / longueur * vitesse * delta * 0.3f;
            boucleFond_mer.x += dx / longueur * vitesse * delta * 0.1f;
            boucleCrevette.x += dx / longueur * vitesse * delta * 0.3f;
            boucle2Fond_mer.x += dx / longueur * vitesse * delta * 0.1f;
            boucle2Crevette.x += dx / longueur * vitesse * delta * 0.3f;
        }

    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}