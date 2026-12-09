#pragma once
#include <cmath>
#include <iostream>
#include <SDL3/SDL.h>
#include "SDL3_image/SDL_image.h"
class entity
{
public:
	//Declaration des variables
	int life = 1;
	bool fire = false;
	float vitesse = 1.0f;
	float px = 1;
	float py = 1;
	SDL_FRect Image = { 1, 1, 10, 10 };
	SDL_Texture* sprite = nullptr;
	//Declaration des fonctions
	virtual void move(float dx, float dy, float delta){ 
		const float longueur = std::sqrt(dx * dx + dy * dy);
		if (longueur == 0.0f)
		{
			return;
		}
		Image.x += dx / longueur * entity::vitesse * delta;
		Image.y += dy / longueur * entity::vitesse * delta;
	};
};

