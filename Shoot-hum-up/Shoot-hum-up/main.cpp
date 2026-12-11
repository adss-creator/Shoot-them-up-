#include <SDL3/SDL_main.h>
#include "player.hpp"
#include "enemy.h"
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>
#include <cmath>
#include <vector>
#include <iostream>




SDL_Texture * chargerImage(SDL_Renderer* rendu, const char* filename) {
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return nullptr;
    }
    const std::string chemin = std::string(base) + "assets/" + filename;
    SDL_Texture* image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image) SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
    return image;
};

void paralaxe(SDL_Renderer* rendu, SDL_FRect& back1, SDL_FRect& back2, float vitesse, float delta) {
	back1.x -= vitesse * delta;
	back2.x -= vitesse * delta;
	if (back1.x + back1.w <= 0) {
		back1.x = back2.x + back2.w;
	}
	if (back2.x + back2.w <= 0) {
		back2.x = back1.x + back1.w;
	}
}


int main(int, char**) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = SDL_CreateWindow("Parallaxe", 800, 450, 0);

    if (!fenetre) {
        SDL_Log("Erreur fenêtre : %s", SDL_GetError());
        SDL_Quit();
        return 2;
    }

    SDL_Renderer* rendu = SDL_CreateRenderer(fenetre, nullptr);

    if (!rendu) {
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 3;
    }
	player user(100, 100);
	ennemy ennemi1(750, 200);
    /*std::vector<ennemy> annemis = {
            {{750, 200, 30, 30},750,200  },
            {{750, 100, 30, 30},750,100  },
            {{750, 300, 30, 30},750,300  },
            {{750,   0, 30, 30},750,0    },
            {{750, 450, 30, 30},750,450  }
    };*/
	SDL_FRect back1 = { 0, 0, 800, 500 };
	SDL_FRect back2 = { 800, 0, 800, 500 };

    SDL_Texture* imageCiel = chargerImage(rendu, "ciel.png");


    Uint64 precedent = SDL_GetTicksNS();
    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }
			if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_SPACE) {
                std::cout << "Position du joueur : (" << user.Image.x << ", " << user.Image.y << ")" << std::endl;
                std::cout << "Position du Background 1 : (" << back1.x << ", " << back1.y << ")" << std::endl;
                std::cout << "Position du Background 2 : (" << back2.x << ", " << back2.y << ")" << std::endl << std::endl << std::endl << std::endl;
			}
        }
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float delta = (maintenant - precedent) / 1e9f;   /*a Conserver c important*/
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        float dx = touches[SDL_SCANCODE_RIGHT] - touches[SDL_SCANCODE_LEFT];
		float dy = touches[SDL_SCANCODE_DOWN] - touches[SDL_SCANCODE_UP];
        const float longueur = std::sqrt(dx * dx + dy * dy);
        if (delta == 0.0f)
        {
            return 1;
        }
        user.move(dx, dy, delta);
		paralaxe(rendu, back1, back2, 100.0f, delta);
        ennemi1.move(1, 1, delta);
		std::cout << "delta : " << delta << std::endl;
		//-----------clear the screen-----------------------------
        SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
        SDL_RenderClear(rendu);
		SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
		SDL_RenderFillRect(rendu, &back1);
        SDL_SetRenderDrawColor(rendu, 0, 0, 255, 255);
        SDL_RenderFillRect(rendu, &back2);
		//-----------draw the player------------------------------
		SDL_SetRenderDrawColor(rendu, 255, 0, 255, 255);
		SDL_RenderFillRect(rendu, &ennemi1.Image);
		
		SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
		SDL_RenderFillRect(rendu, &user.Image);
		//-----------draw the background--------------------------
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
