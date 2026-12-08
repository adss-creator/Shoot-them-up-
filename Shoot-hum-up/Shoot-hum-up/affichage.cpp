#include "SDL3/SDL_main.h"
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

// Chargement des images
void chargerImages(SDL_Renderer* rendu) {
    SDL_Texture* imagefond_mer = chargerImage(rendu, "fond-mer.webp");
    SDL_Texture* imageCrevette = chargerImage(rendu, "crevette.webp");
}
auto boucler = [](SDL_FRect& gauche, SDL_FRect& centre, SDL_FRect& droite) {
    const float largeur = centre.w;
    if (gauche.x >= largeur * 2.0f) gauche.x -= largeur * 3.0f;
    if (centre.x >= largeur * 2.0f) centre.x -= largeur * 3.0f;
    if (droite.x >= largeur * 2.0f) droite.x -= largeur * 3.0f;
};


