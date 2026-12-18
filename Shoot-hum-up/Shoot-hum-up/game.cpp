#include <SDL3/SDL_main.h>
#include <algorithm>
#include <vector>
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
#include "waves.txt"
#include "bullet.h"



enum class EtatJeu {
    MENU,
    JEU,
    PAUSE,
    GAME_OVER
};

int main(int, char**) {
	Materiau Sun;
	Sun.vitesse = 0.0f;
	Sun.coef = 0.5f;
	Materiau cloud;
	cloud.vitesse = 5.0f;
	cloud.coef = 0.1f;
	Materiau island;
	island.vitesse = 5.0f;
	island.coef = 0.3f;
    Materiau wave;
    wave.vitesse = 10.0f;
    wave.coef = 1.0f;
	Materiau dune1;
	dune1.vitesse = 30.0f;
	dune1.coef = 1.0f;
	dune1.image = { 0, 0, 800 * 4, 460 };
	dune1.image2 = { 800 * 4, 0, 800 * 4, 460 };
	Materiau dune2;
	dune2.vitesse = 40.0f;
	dune2.coef = 1.0f;
	Materiau lightBack1;
	lightBack1.vitesse = 30.0f;
	lightBack1.coef = 0.5f;
	Materiau lightBack2;
	lightBack2.vitesse = 40.0f;
	lightBack2.coef = 0.5f;
    Materiau light;
	light.vitesse = 20.0f;
	light.coef = 1.0f;
	Materiau blueFiltre;
	blueFiltre.vitesse = 20.0f;
	blueFiltre.coef = 1.0f;
	blueFiltre.image.y -= 3;
	blueFiltre.image2.y -= 3;
	Materiau sand;
	sand.vitesse = 50.0f;
	sand.coef = 1.0f;


	std::vector<bullet> B;
    std::vector<bullet> Bn;
    std::vector<ennemy> E;

//Erreur
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window* fenetre = SDL_CreateWindow("Parallaxe", 800, 460, 0);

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

    SDL_Texture* imageSun = chargerImage(rendu, "sprite/sun.png");
    SDL_Texture* imageCloud = chargerImage(rendu, "sprite/cloud.png");
    SDL_Texture* imageIsland = chargerImage(rendu, "sprite/island.png");
    SDL_Texture* imageWave = chargerImage(rendu, "sprite/wave.png");
    SDL_Texture* imageDune1 = chargerImage(rendu, "sprite/dune long.png");
    SDL_Texture* imageDune2 = chargerImage(rendu, "sprite/dune.png");
    SDL_Texture* imageLightBack1 = chargerImage(rendu, "sprite/light water3.png");
    SDL_Texture* imageLightBack2 = chargerImage(rendu, "sprite/light water2.png");
    SDL_Texture* imageLight = chargerImage(rendu, "sprite/light water.png");
    SDL_Texture* imageBlueFiltre = chargerImage(rendu, "sprite/blue filtre.png");
    SDL_Texture* imageSand = chargerImage(rendu, "sprite/sable 1.png");
    SDL_Texture* imagePlayer = chargerImage(rendu, "sprite/crevet.png");
    if (!imageSun || !imageCloud || !imageIsland || !imageWave || !imageDune1 || !imageDune2 || !imageLightBack1 || !imageLightBack2 || !imageLight || !imageBlueFiltre || !imageSand) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 2;
    }


    /*SDL_FRect ciel = { 0, 0, 800, 450 };
    SDL_FRect mer = { 0, 0, 800, 450 };
    SDL_FRect sable = { 0, 0, 800, 450 };*/

   
    Uint64 precedent = SDL_GetTicksNS();

    player user(1,1);
	ennemy enn(400, 200);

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
			if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_F || evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_G) {
				B.emplace_back(user.Image.x + user.Image.w + 15, user.Image.y + user.Image.h / 2, true); 
			}
			if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_H) {
				E.emplace_back(300 + rand() % 800, rand() % 400);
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
        
		
		cloud.deplacer(delta);
		island.deplacer(delta);
		wave.deplacer(delta);
		dune1.deplacer(delta);
		dune2.deplacer(delta);
		lightBack1.deplacer(delta);
		lightBack2.deplacer(delta);
		light.deplacer(delta);
		blueFiltre.deplacer(delta);
		sand.deplacer(delta);

		user.move(-dx, -dy, delta);
		

        for (int y = 0; y < E.size(); ++y) {
            if (E[y].life > 0) {
                E[y].move(1, 0, delta,Bn);
                std::cout << E[y].Image.x << std::endl;
                for (int i = 0; i < B.size(); ++i) {
                    if (E[y].Image.x > 800 || SDL_HasRectIntersectionFloat(&B[i].Image, &E[y].Image)) {
                        E[y].life -= 1;
                    }
                }
            }
        }

        for (auto Bull = Bn.begin(); Bull != Bn.end();) {
            Bull->move(1, 0, delta);
            std::cout << Bull->Image.x << std::endl;
            if (Bull->Image.x > 800 || SDL_HasRectIntersectionFloat(&user.Image, &Bn[Bull - Bn.begin()].Image)) {
                user.life += 1;
                Bull = Bn.erase(Bull);
            }
            else if (Bull->Image.x < 0) {
                Bull = Bn.erase(Bull);
            }
            else {
                ++Bull;
            }
        }


        for (auto Bull = B.begin(); Bull != B.end();) {
			Bull->move(1, 0, delta);
            std::cout << Bull->Image.x << std::endl;
			if (Bull->Image.x > 800 || SDL_HasRectIntersectionFloat(&user.Image, &B[Bull - B.begin()].Image)) {
				user.life -= 1;
				Bull = B.erase(Bull);
			}
            else {
                ++Bull;
            }
        }
        
        SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
        SDL_RenderClear(rendu);
        SDL_RenderTexture(rendu, imageSun, nullptr, &Sun.image);
        SDL_RenderTexture(rendu, imageCloud, nullptr, &cloud.image);
        SDL_RenderTexture(rendu, imageCloud, nullptr, &cloud.image2);
        SDL_RenderTexture(rendu, imageIsland, nullptr, &island.image);
        SDL_RenderTexture(rendu, imageIsland, nullptr, &island.image2);
        SDL_RenderTexture(rendu, imageWave, nullptr, &wave.image);
        SDL_RenderTexture(rendu, imageWave, nullptr, &wave.image2);
		SDL_RenderTexture(rendu, imageDune1, nullptr, &dune1.image);
		SDL_RenderTexture(rendu, imageDune1, nullptr, &dune1.image2);
        SDL_RenderTexture(rendu, imageDune2, nullptr, &dune2.image);
        SDL_RenderTexture(rendu, imageDune2, nullptr, &dune2.image2);
        SDL_RenderTexture(rendu, imageLightBack1, nullptr, &lightBack1.image);
        SDL_RenderTexture(rendu, imageLightBack1, nullptr, &lightBack1.image2);
        SDL_RenderTexture(rendu, imageLightBack2, nullptr, &lightBack2.image);
        SDL_RenderTexture(rendu, imageLightBack2, nullptr, &lightBack2.image2);
        SDL_RenderTexture(rendu, imageLight, nullptr, &light.image);
        SDL_RenderTexture(rendu, imageLight, nullptr, &light.image2);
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
       
        SDL_RenderTexture(rendu, imageBlueFiltre, nullptr, &blueFiltre.image);
        SDL_RenderTexture(rendu, imageBlueFiltre, nullptr, &blueFiltre.image2);
        SDL_RenderTexture(rendu, imageSand, nullptr, &sand.image);
        SDL_RenderTexture(rendu, imageSand, nullptr, &sand.image2);
		SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
		for (int i = 0; i < B.size(); ++i) {
			SDL_RenderFillRect(rendu, &B[i].Image);
		}
        for (int i = 0; i < Bn.size(); ++i) {
            SDL_RenderFillRect(rendu, &Bn[i].Image);
        }
		SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
        for (int i = 0; i < E.size(); ++i) {
            if (E[i].life > 0) {
                SDL_RenderFillRect(rendu, &E[i].Image);
            }
        }
        SDL_RenderPresent(rendu);

		if (user.life <= 0) {
			enCours = false;
		}
    }

    SDL_DestroyTexture(imageSun);
    SDL_DestroyTexture(imageCloud);
    SDL_DestroyTexture(imageIsland);
    SDL_DestroyTexture(imageWave);
    SDL_DestroyTexture(imageDune1);
    SDL_DestroyTexture(imageDune2);
    SDL_DestroyTexture(imageLightBack1);
    SDL_DestroyTexture(imageLightBack2);
    SDL_DestroyTexture(imageLight);
    SDL_DestroyTexture(imagePlayer);
    SDL_DestroyTexture(imageEnnemiType1);
    SDL_DestroyTexture(imageEnnemiType2);
    SDL_DestroyTexture(imageEnnemiType3);
    SDL_DestroyTexture(imageMenu);
    SDL_DestroyTexture(imageBlueFiltre);
    SDL_DestroyTexture(imageSand);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}