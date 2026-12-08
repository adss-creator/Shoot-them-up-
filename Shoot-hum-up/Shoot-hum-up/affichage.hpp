#pragma once
#include <SDL3/SDL_main.h>
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>

SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* filename);;

SDL_Window* fenetre = SDL_CreateWindow("Parallaxe", 800, 450, 0);

SDL_Renderer* rendu = SDL_CreateRenderer(fenetre, nullptr);


// Chargement des images
void chargerImages(SDL_Renderer* rendu);



SDL_FRect fond_mer = { 0, 0, 800, 450 };
SDL_FRect crevette = { 0, 0, 800, 450 };

SDL_FRect boucleFond_mer = { 800, 0, 1500, 450 };
SDL_FRect boucleCrevette = { 800, 0, 800, 450 };

SDL_FRect boucle2Fond_mer = { 1600, 0, 1500, 450 };
SDL_FRect boucle2Crevette = { 1600, 0, 800, 450 };
