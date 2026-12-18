#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>
#include "affichage.hpp"
 
SDL_Texture* chargerImage(SDL_Renderer* rendu, const char* filename) {
    const char* base = SDL_GetBasePath();
    if (!base) {
        SDL_Log("Dossier du jeu : %s", SDL_GetError());
        return nullptr;
    }
    const std::string chemin = std::string(base) + "assets/" + filename;
    SDL_Texture* image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image) SDL_Log("Chargement de %s : %s", chemin.c_str(), SDL_GetError());
    return image;
}



void deplacement(SDL_FRect& fond_mer, SDL_FRect& crevette, SDL_FRect& boucleFond_mer, SDL_FRect& boucleCrevette, SDL_FRect& boucle2Fond_mer, SDL_FRect& boucle2Crevette, float dx, float longueur, float vitesse, float delta)
{
    fond_mer.x += dx / longueur * vitesse * delta * 0.1f;
    crevette.x += dx / longueur * vitesse * delta * 0.3f;
    boucleFond_mer.x += dx / longueur * vitesse * delta * 0.1f;
    boucleCrevette.x += dx / longueur * vitesse * delta * 0.3f;
    boucle2Fond_mer.x += dx / longueur * vitesse * delta * 0.1f;
    boucle2Crevette.x += dx / longueur * vitesse * delta * 0.3f;
}




auto boucler = [](SDL_FRect& gauche, SDL_FRect& centre, SDL_FRect& droite) {
    const float largeur = centre.w;
    if (gauche.x >= largeur * 2.0f) gauche.x -= largeur * 3.0f;
    if (centre.x >= largeur * 2.0f) centre.x -= largeur * 3.0f;
    if (droite.x >= largeur * 2.0f) droite.x -= largeur * 3.0f;
};


void Menu(SDL_Renderer* rendu, SDL_Texture* image, SDL_Texture* imageBalises)
{
	SDL_RenderClear(rendu);
	SDL_RenderTexture(rendu, image, nullptr, nullptr);
	SDL_RenderTexture(rendu, imageBalises, nullptr, &boutonRappel);
	SDL_RenderPresent(rendu);
}