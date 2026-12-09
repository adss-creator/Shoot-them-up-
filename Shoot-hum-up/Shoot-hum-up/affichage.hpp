#pragma once
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>

bool dessiner(SDL_Renderer* rendu, SDL_Texture* image, SDL_Texture* imageBalises);

constexpr SDL_FRect boutonRappel{ 1920, 1080, 172, 36 };


SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* filename);;

// Chargement des images
void chargerImages(SDL_Renderer* rendu);

void vitesse(SDL_FRect& fond_mer, SDL_FRect& crevette, SDL_FRect& boucleFond_mer, SDL_FRect& boucleCrevette, SDL_FRect& boucle2Fond_mer, SDL_FRect& boucle2Crevette, float dx, float longueur, float vitesse, float delta);

			