#include <SDL3/SDL_main.h>
#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>
#include <cmath>
#include "game.hpp"
#include <iostream>
#include "player.hpp"
#include "affichage.hpp"
#include "materiaux.hpp"
#include "enemy.h"
#include <vector>
#include "waves.hpp"

enum class EtatJeu {
    MENU,
    JEU,
    PAUSE,
    GAME_OVER
};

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

    SDL_Window* fenetre = SDL_CreateWindow("Parallaxe", 1920, 1080, 0);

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
    SDL_Texture* imageEnnemiType1 = chargerImage(rendu, "poisson-protection.png");
    SDL_Texture* imageEnnemiType2 = chargerImage(rendu, "blopfish.png");
    SDL_Texture* imageEnnemiType3 = chargerImage(rendu, "poisson-lanthern.png");
    SDL_Texture* imageMenu = chargerImage(rendu, "menu.png");
    if (!imageCiel || !imageMer || !imageSable || !imagePlayer || !imageEnnemiType2 || !imageEnnemiType1 || !imageEnnemiType3 || !imageMenu) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 2;
    }


    /*SDL_FRect ciel = { 0, 0, 800, 450 };
    SDL_FRect mer = { 0, 0, 800, 450 };
    SDL_FRect sable = { 0, 0, 800, 450 };*/

   
    Uint64 precedent = SDL_GetTicksNS();

    player user(1, 1);

    std::vector<Spawn> vagues = chargerVagues("waves.txt");
    std::vector<ennemy> ennemis;
    size_t prochain = 0;
    float temps = 0.0f;
    float prochainSpawn = 0.0f;

	EtatJeu etat = EtatJeu::MENU;
 
    bool enCours = true;
    while (enCours) {
        int vagueActuelle = 1;
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
			etat = EtatJeu::MENU;
            if (evenement.type == SDL_EVENT_QUIT || evenement.key.scancode == SDL_SCANCODE_ESCAPE) {
                enCours = false;
            }
            if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_SPACE) {
                std::cout << "Position du joueur : (" << user.Image.x << ", " << user.Image.y << ")" << std::endl;
                std::cout << "Position du Background 1 : (" << ciel.image.x << ", " << ciel.image.y << ")" << std::endl;
                std::cout << "Position du Background 2 : (" << mer.image.x << ", " << mer.image.y << ")" << std::endl << std::endl << std::endl << std::endl;
            }
			if (evenement.key.scancode == SDL_SCANCODE_P) {
				if (etat == EtatJeu::JEU) {
					etat = EtatJeu::PAUSE;
				}
				else if (etat == EtatJeu::PAUSE) {
					etat = EtatJeu::JEU;
				}
			}
        }
        if (!enCours) break;

        const Uint64 maintenant = SDL_GetTicksNS();
        const float delta = (maintenant - precedent) / 1e9f;
        precedent = maintenant;
        const bool* touches = SDL_GetKeyboardState(nullptr);
		if (etat == EtatJeu::MENU) {
			SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
			SDL_RenderClear(rendu);

			SDL_FRect boutonRappel{ 0, 0, 1920, 1080 };

			SDL_RenderTexture(rendu, imageMenu, nullptr, &boutonRappel);
			SDL_RenderPresent(rendu);

            continue;
		}
		if (etat == EtatJeu::MENU && touches[SDL_SCANCODE_RETURN]) {
			etat = EtatJeu::JEU;
		}
		else if (etat == EtatJeu::JEU) {
			// Code du jeu ici
		}
		else if (etat == EtatJeu::PAUSE) {
        /*
            SDL_Texture* imageBalises = chargerImage(rendu, "balises.png");*/
		}
		else if (etat == EtatJeu::GAME_OVER) {
          /*
            SDL_Texture* imageBalises = chargerImage(rendu, "balises.png");*/
		}
        if (prochain < vagues.size())
        {
            int numeroVague = vagues[prochain].vague;

            if (numeroVague == vagueActuelle)
            {
                temps += delta;

                if (prochain < vagues.size() &&
                    temps >= prochainSpawn)
                {
                    const Spawn& spawn = vagues[prochain];

                    ennemis.emplace_back(
                        spawn.x,
                        spawn.y,
                        spawn.type
                    );

                    ennemis.back().vitesse = spawn.vitesse;
                    ennemis.back().Image.w = spawn.largeurEnnemi;
                    ennemis.back().Image.h = spawn.hauteurEnnemi;

                    prochain++;

					prochainSpawn = spawn.delay;
                }
            }
			/*else if (ennemis.empty() && numeroVague > vagueActuelle)
			{
				vagueActuelle++;
			}*/
        }
        float dx = touches[SDL_SCANCODE_LEFT] - touches[SDL_SCANCODE_RIGHT];
		float dy = touches[SDL_SCANCODE_UP] - touches[SDL_SCANCODE_DOWN];
        const float longueur = std::sqrt(dx * dx);
        if (delta == 0.0f)
        {
            return 1;
        }
       
        for (ennemy& ennemi : ennemis)
        {
            ennemi.move(1, 1, delta);
            SDL_Texture* texture = imageEnnemiType1;

            if (ennemi.type == 2)
            {
                texture = imageEnnemiType2;
            }
            else if (ennemi.type == 3)
            {
                texture = imageEnnemiType3;
            }

            SDL_RenderTexture(rendu, texture, nullptr, &ennemi.Image);

        }


		ciel.deplacer(delta);
		mer.deplacer(delta);
		sable.deplacer(delta);
		user.move(-dx, -dy, delta);
        

		SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
        SDL_RenderClear(rendu);
        SDL_RenderTexture(rendu, imageCiel, nullptr, &ciel.image);
        SDL_RenderTexture(rendu, imageCiel, nullptr, &ciel.image2);
        SDL_RenderTexture(rendu, imageMer, nullptr, &mer.image);
        SDL_RenderTexture(rendu, imageMer, nullptr, &mer.image2);
        SDL_RenderTexture(rendu, imageSable, nullptr, &sable.image);
        SDL_RenderTexture(rendu, imageSable, nullptr, &sable.image2);   
        SDL_RenderTexture(rendu, imagePlayer, nullptr, &user.Image);
        for (ennemy& ennemi : ennemis)
        {
            SDL_Texture* texture = imageEnnemiType1;

            if (ennemi.type == 2)
            {
                texture = imageEnnemiType2;
            }
            else if (ennemi.type == 3)
            {
                texture = imageEnnemiType3;
            }

            SDL_RenderTexture(rendu, texture, nullptr, &ennemi.Image);
        }
        SDL_RenderPresent(rendu);
		SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
       
    }

    SDL_DestroyTexture(imageCiel);
    SDL_DestroyTexture(imageMer);
    SDL_DestroyTexture(imageSable);
    SDL_DestroyTexture(imagePlayer);
    SDL_DestroyTexture(imageEnnemiType1);
    SDL_DestroyTexture(imageEnnemiType2);
    SDL_DestroyTexture(imageEnnemiType3);
    SDL_DestroyTexture(imageMenu);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}