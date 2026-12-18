#include "game.hpp"
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <vector>
#include "SDL3_image/SDL_image.h"
#include <string>
#include <cmath>
#include <iostream>
#include "player.hpp"
#include "affichage.hpp"
#include "materiaux.hpp"
#include "enemy.h"
#include "bullet.h"
#include "wave.h"
#include "boss.h"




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
    SDL_Texture* imageEnnemiType1 = chargerImage(rendu, "imageEnnemiType1.png");
    SDL_Texture* imageEnnemiType2 = chargerImage(rendu, "imageEnnemiType2.png");
    SDL_Texture* imageEnnemiType3 = chargerImage(rendu, "imageEnnemiType3.png");
    SDL_Texture* imagePlayer = chargerImage(rendu, "sprite/crevet.png");
    SDL_Texture* pause = chargerImage(rendu, "pause.png");
    SDL_Texture* lose = chargerImage(rendu, "lose.png");
    if (!imageSun || !imageCloud || !imageIsland || !imageWave || !imageDune1 || !imageDune2 || !imageLightBack1 || !imageLightBack2 || !imageLight || !imageBlueFiltre || !imageSand || !imageEnnemiType1 || !imageEnnemiType2 || !imageEnnemiType3 || !imagePlayer || !pause || !lose) {
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 2;
    }


    /*SDL_FRect ciel = { 0, 0, 800, 450 };
    SDL_FRect mer = { 0, 0, 800, 450 };
    SDL_FRect sable = { 0, 0, 800, 450 };*/

   
    Uint64 precedent = SDL_GetTicksNS();

    player user(400,250);
    boss boss(15000, 100, 3);
    

    std::vector<Spawn> vagues = chargerVagues("waves.txt");
    std::vector<ennemy> ennemis;
    size_t prochain = 0;
    float temps = 0.0f;
    float prochainSpawn = vagues.empty() ? 0.0f : vagues.front().delay;
    int vagueActuelle = vagues.empty() ? 0 : vagues.front().vague;
    float interVagueTimer = 0.0f;
    bool interVague = false;
    bool pauses = false;
    bool enCours = true;
    while (enCours) {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT || (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_ESCAPE)) {
                enCours = false;
            }
            if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.scancode == SDL_SCANCODE_H) {
                pauses = !pauses;
                precedent = SDL_GetTicksNS();
            }
            if (!pauses && evenement.type == SDL_EVENT_KEY_DOWN && (evenement.key.scancode == SDL_SCANCODE_F || evenement.key.scancode == SDL_SCANCODE_G)) {
				B.emplace_back(user.Image.x + user.Image.w + 15, user.Image.y + user.Image.h / 2, true); 
			}
        }
        if (!enCours) break;

        if (pauses) {
            SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
            SDL_RenderClear(rendu);
            SDL_FRect pauseRect = { 0.0f, 0.0f, 800.0f, 460.0f };
            SDL_RenderTexture(rendu, pause, nullptr, &pauseRect);
            SDL_RenderPresent(rendu);
            SDL_Delay(16);
            continue;
        }

        const Uint64 maintenant = SDL_GetTicksNS();
        const float delta = (maintenant - precedent) / 1e9f;
        precedent = maintenant;
        if (delta <= 0.0f) {
            continue;
        }
        const bool* touches = SDL_GetKeyboardState(nullptr);

        if (interVague)
        {
            interVagueTimer -= delta;

            if (interVagueTimer <= 0.0f)
            {
                interVague = false;
                temps = 0.0f;
                prochainSpawn = 0.0f;
            }
        }
        else if (prochain < vagues.size() && vagues[prochain].vague == vagueActuelle)
        {
            temps += delta;

            if (temps >= prochainSpawn)
            {
                const Spawn& spawn = vagues[prochain];
                const float largeur = std::max(1.0f, spawn.largeurEnnemi);
                const float hauteur = std::max(1.0f, spawn.hauteurEnnemi);
                const float spawnX = std::clamp(spawn.x, 0.0f, 800.0f - largeur);
                const float spawnY = std::clamp(spawn.y, 40.0f, 460.0f - hauteur);

                ennemis.emplace_back(spawnX, spawnY, spawn.type);
                ennemis.back().vitesse = spawn.vitesse;
                ennemis.back().Image.w = largeur;
                ennemis.back().Image.h = hauteur;

                ++prochain;
                prochainSpawn = temps + spawn.delay;
            }
        }

        float dx = touches[SDL_SCANCODE_LEFT] - touches[SDL_SCANCODE_RIGHT];
		float dy = touches[SDL_SCANCODE_UP] - touches[SDL_SCANCODE_DOWN];
        const float longueur = std::sqrt(dx * dx + dy * dy);
		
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
        boss.move(1, 2, delta, Bn);

        for (auto Bull = B.begin(); Bull != B.end();)
        {
            if (boss.life > 0 && SDL_HasRectIntersectionFloat(&Bull->Image, &boss.Image))
            {
                boss.life -= 1;
                Bull = B.erase(Bull);

                if (boss.life <= 0)
                {
                    user.points += 100;
                }
            }
            else
            {
                ++Bull;
            }
        }
		

        for (size_t y = 0; y < ennemis.size(); ++y) {
            if (ennemis[y].life > 0) {
                ennemis[y].move(1, 0, delta,Bn);

                for (auto Bull = B.begin(); Bull != B.end();)
                {
                    if (SDL_HasRectIntersectionFloat(&Bull->Image, &ennemis[y].Image))
                    {
                        ennemis[y].life -= 1;
                        Bull = B.erase(Bull);

                        if (ennemis[y].life <= 0)
                        {
                            user.points += 10;
                        }
                    }
                    else
                    {
                        ++Bull;
                    }
                }
            }
        }

        for (auto Bull = Bn.begin(); Bull != Bn.end();) {
            Bull->move(1, 0, delta);
            if (SDL_HasRectIntersectionFloat(&user.Image, &Bull->Image)) {
                user.life -= 1;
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
            if (Bull->Image.x > 800) {
				Bull = B.erase(Bull);
			}
            else {
                ++Bull;
            }
        }

        ennemis.erase(
            std::remove_if(ennemis.begin(), ennemis.end(),
                [](const ennemy& ennemi) { return ennemi.life <= 0; }),
            ennemis.end());

        if (!interVague && prochain < vagues.size() &&
            vagues[prochain].vague > vagueActuelle && ennemis.empty())
        {
            vagueActuelle = vagues[prochain].vague;
            interVague = true;
            interVagueTimer = 2.0f;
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
        if (boss.life > 0) {
            SDL_RenderTexture(rendu, imageEnnemiType3, nullptr, &boss.Image);
        }
        SDL_RenderTexture(rendu, imagePlayer, nullptr, &user.Image);
        /*for (ennemy& ennemi : ennemis)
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
        }*/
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
        for (const ennemy& ennemi : ennemis) {
            if (ennemi.life <= 0) {
                continue;
            }

            SDL_Texture* texture = imageEnnemiType1;
            if (ennemi.type == 2) {
                texture = imageEnnemiType2;
            }
            else if (ennemi.type == 3) {
                texture = imageEnnemiType3;
            }

            SDL_RenderTexture(rendu, texture, nullptr, &ennemi.Image);
        }

        SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
        std::string interface = "Points: " + std::to_string(user.points) +
            "    Vie: " + std::to_string(user.life);
        SDL_RenderDebugText(rendu, 20.0f, 20.0f, interface.c_str());

        if (interVague)
        {
            std::string message = "Vague " + std::to_string(vagueActuelle);
            SDL_RenderDebugText(rendu, 360.0f, 220.0f, message.c_str());
        }

        SDL_RenderPresent(rendu);

        if (user.life <= 0) {
            SDL_FRect loses = { 0.0f, 0.0f, 800.0f, 460.0f };
            SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
            SDL_RenderClear(rendu);
            SDL_RenderTexture(rendu, lose, nullptr, &loses);
            SDL_RenderPresent(rendu);
            SDL_Delay(3000);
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
    SDL_DestroyTexture(imageBlueFiltre);
    SDL_DestroyTexture(imageSand);
    SDL_DestroyTexture(lose);
    SDL_DestroyTexture(pause);
    SDL_DestroyTexture(imageEnnemiType1);
    SDL_DestroyTexture(imageEnnemiType2);
    SDL_DestroyTexture(imageEnnemiType3);
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}