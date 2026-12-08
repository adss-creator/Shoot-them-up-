#include <SDL3/SDL_main.h>
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>
#include <cmath>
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


int main(int, char**) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = SDL_CreateWindow("Parallaxe", 800, 450, 0);

    if (!fenetre) {
        SDL_Log("Erreur fenêtre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* rendu = SDL_CreateRenderer(fenetre, nullptr);

    if (!rendu) {
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    // Chargement des images
    SDL_Texture* imageCiel = chargerImage(rendu, "ciel.png");
    SDL_Texture* imageMontagnes = chargerImage(rendu, "montagnes.png");
    SDL_Texture* imageForet = chargerImage(rendu, "foret.png");
    SDL_Texture* imagePremierPlan = chargerImage(rendu, "premier-plan.png");



    SDL_FRect ciel = { 0, 0, 800, 450 };
    SDL_FRect montagnes = { 0, 0, 800, 450 };
    SDL_FRect foret = { 0, 0, 800, 450 };
    SDL_FRect premierPlan = { 0, 0, 800, 450 };

    SDL_FRect boucleCiel = { 800, 0, 1500, 450 };
    SDL_FRect boucleMontagnes = { 800, 0, 800, 450 };
    SDL_FRect boucleForet = { 800, 0, 800, 450 };
    SDL_FRect bouclePremierPlan = { 800, 0, 800, 450 };

    SDL_FRect boucle2Ciel = { 1600, 0, 1500, 450 };
    SDL_FRect boucle2Montagnes = { 1600, 0, 800, 450 };
    SDL_FRect boucle2Foret = { 1600, 0, 800, 450 };
    SDL_FRect boucle2PremierPlan = { 1600, 0, 800, 450 };


    constexpr float vitesse = 200000.0f;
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
        const float delta = (maintenant - precedent) / 1e9f;   /*a Conserver c important*/
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
        float dx = touches[SDL_SCANCODE_LEFT] - touches[SDL_SCANCODE_RIGHT];
		float dy = touches[SDL_SCANCODE_UP] - touches[SDL_SCANCODE_DOWN];
        const float longueur = std::sqrt(dx * dx + dy * dy);
        if (longueur > 0.0f) {
            ciel.x += dx / longueur * vitesse * delta * 0.1f;
            montagnes.x += dx / longueur * vitesse * delta * 0.3f;
            foret.x += dx / longueur * vitesse * delta * 0.5f;
            premierPlan.x += dx / longueur * vitesse * delta * 0.7f;
            boucleCiel.x += dx / longueur * vitesse * delta * 0.1f;
            boucleMontagnes.x += dx / longueur * vitesse * delta * 0.3f;
            boucleForet.x += dx / longueur * vitesse * delta * 0.5f;
            bouclePremierPlan.x += dx / longueur * vitesse * delta * 0.7f;
            boucle2Ciel.x += dx / longueur * vitesse * delta * 0.1f;
            boucle2Montagnes.x += dx / longueur * vitesse * delta * 0.3f;
            boucle2Foret.x += dx / longueur * vitesse * delta * 0.5f;
            boucle2PremierPlan.x += dx / longueur * vitesse * delta * 0.7f;
        }

        auto boucler = [](SDL_FRect& gauche, SDL_FRect& centre, SDL_FRect& droite) {
            const float largeur = centre.w;
            if (gauche.x <= -largeur) gauche.x += largeur * 3.0f;
            if (centre.x <= -largeur) centre.x += largeur * 3.0f;
            if (droite.x <= -largeur) droite.x += largeur * 3.0f;
            if (gauche.x >= largeur * 2.0f) gauche.x -= largeur * 3.0f;
            if (centre.x >= largeur * 2.0f) centre.x -= largeur * 3.0f;
            if (droite.x >= largeur * 2.0f) droite.x -= largeur * 3.0f;
            };
        boucler(boucle2Ciel, ciel, boucleCiel);
        boucler(boucle2Montagnes, montagnes, boucleMontagnes);
        boucler(boucle2Foret, foret, boucleForet);
        boucler(boucle2PremierPlan, premierPlan, bouclePremierPlan);

        SDL_RenderTexture(rendu, imageCiel, nullptr, &ciel);
        SDL_RenderTexture(rendu, imageCiel, nullptr, &boucleCiel);
        SDL_RenderTexture(rendu, imageCiel, nullptr, &boucle2Ciel);
        SDL_RenderTexture(rendu, imageMontagnes, nullptr, &montagnes);
        SDL_RenderTexture(rendu, imageMontagnes, nullptr, &boucleMontagnes);
        SDL_RenderTexture(rendu, imageMontagnes, nullptr, &boucle2Montagnes);
        SDL_RenderTexture(rendu, imageForet, nullptr, &foret);
        SDL_RenderTexture(rendu, imageForet, nullptr, &boucleForet);
        SDL_RenderTexture(rendu, imageForet, nullptr, &boucle2Foret);
        SDL_RenderTexture(rendu, imagePremierPlan, nullptr, &premierPlan);
        SDL_RenderTexture(rendu, imagePremierPlan, nullptr, &bouclePremierPlan);
        SDL_RenderTexture(rendu, imagePremierPlan, nullptr, &boucle2PremierPlan);
        SDL_RenderPresent(rendu);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
