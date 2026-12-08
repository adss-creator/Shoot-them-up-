#pragma once
#include <cmath>
#include <iostream>
#include <SDL3/SDL.h>
#include "SDL3_image/SDL_image.h"
class entity
{
public:
	//Declaration des variables
	SDL_FRect Image_ = { 0, 0, 800, 450 };
	int life = 1;
	bool fire = false;
	float vitesse = 1.0f;
	float px = 0.0f;
	float py = 0.0f;

	//Declaration des fonctions
	virtual void move(float dx, float dy, float delta){ 
		const float longueur = std::sqrt(dx * dx + dy * dy);
		px += dx / longueur * entity::vitesse * delta;
		py += dy / longueur * entity::vitesse * delta;
	};
};

