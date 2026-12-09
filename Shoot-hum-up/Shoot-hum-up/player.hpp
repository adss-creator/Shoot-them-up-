#pragma once
#include "entity.h"
#include <SDL3_image/SDL_image.h>
class player : public entity
{
public:
	int life = 3;
	SDL_FRect Image = { 1, 1, 50, 50 };
	SDL_Color couleur = { 20, 30, 30, 255 };
	int points = 0;
	void move(float dx, float dy, float delta) override {
		const float longueur = std::sqrt(dx * dx + dy * dy);
		if (longueur == 0.0f)
		{
			return;
		}
		px += dx / longueur * entity::vitesse * delta * 200;
		py += dy / longueur * entity::vitesse * delta * 200;
		Image.x = px;
		Image.y = py;
	};                                                                                                                                      
};

