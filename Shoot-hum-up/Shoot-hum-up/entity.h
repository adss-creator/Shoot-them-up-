#pragma once
#include <cmath>
#include "bullet.h"
#include <iostream>
#include <SDL3/SDL.h>
#include "SDL3_image/SDL_image.h"
class entity
{
public:

	entity(float x, float y, float w, float h, float vitesse) : Image{ x, y, w, h }, vitesse{ vitesse } {}

	//Declaration des variables
	int life = 1;
	SDL_FRect Image = { 1, 1, 10, 10 };
	bool fire = false;
	int loadFire = 0;
	float vitesse = 1.0f;
	SDL_Texture* sprite = nullptr;


	//Declaration des fonctions
	virtual void fire(std::vector<bullet>& Balls) {
		if (loadFire >= 6) {
			loadFire = 0;
			Balls.emplace_back(entity::Image.x - 8, entity::Image.y + entity::Image.h / 2);
		}
		else {
			loadFire++;
		}
	};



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

