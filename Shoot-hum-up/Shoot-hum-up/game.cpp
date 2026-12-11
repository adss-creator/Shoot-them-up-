#include "game.hpp"
#include <SDL3/SDL_main.h>
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>
#include <cmath>
#include <iostream>
#include "player.hpp"
#include "affichage.hpp"
#include "materiaux.hpp"


int main(int, char**) {
	Materiau ciel;
	ciel.vitesse = 50.0f;
	ciel.coef = 0.5f;
	Materiau mer;
	mer.vitesse = 100.0f;
	mer.coef = 0.75f;
	Materiau sable;
	sable.vitesse = 200.0f;
	sable.coef = 1.0f;
  
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = SDL_CreateWindow("Parallaxe", 800, 450, 0);

    SDL_Renderer* rendu = SDL_CreateRenderer(fenetre, nullptr);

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

    SDL_Texture* imageCiel = chargerImage(rendu, "ciel.png");
    SDL_Texture* imageMer = chargerImage(rendu, "mer.png");
    SDL_Texture* imageSable = chargerImage(rendu, "sable.png");
    SDL_Texture* imagePlayer = chargerImage(rendu, "player.png");
    if (!imageCiel || !imageMer || !imageSable || !imagePlayer) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 2;
    }


    /*SDL_FRect ciel = { 0, 0, 800, 450 };
    SDL_FRect mer = { 0, 0, 800, 450 };
    SDL_FRect sable = { 0, 0, 800, 450 };*/
    SDL_FRect player = { 0, 0, 800, 450 };
    SDL_FRect ennemie = { 100, 100, 50, 50 };

   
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
		
		ciel.deplacer(delta);
		mer.deplacer(delta);
		sable.deplacer(delta);

		SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
        SDL_RenderClear(rendu);
        SDL_RenderTexture(rendu, imageCiel, nullptr, &ciel.image);
        SDL_RenderTexture(rendu, imageCiel, nullptr, &ciel.image2);
        SDL_RenderTexture(rendu, imageMer, nullptr, &mer.image);
        SDL_RenderTexture(rendu, imageMer, nullptr, &mer.image2);
        SDL_RenderTexture(rendu, imageSable, nullptr, &sable.image);
        SDL_RenderTexture(rendu, imageSable, nullptr, &sable.image2);   
        SDL_RenderTexture(rendu, imagePlayer, nullptr, &player);
        SDL_RenderPresent(rendu);
    }

    SDL_DestroyTexture(imageCiel);
    SDL_DestroyTexture(imageMer);
    SDL_DestroyTexture(imageSable);
    SDL_DestroyTexture(imagePlayer);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}