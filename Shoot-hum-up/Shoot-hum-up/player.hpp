#pragma once
#include "entity.h"
#include <iostream>
#include "game.hpp"
#include <algorithm>
#include <SDL3_image/SDL_image.h>
class player : public entity
{
public:
	//----constructeur---------------------------------------
	player(float x, float y) : entity(x, y, 84, 52, 2.0f,1) {}
	
	//----variables------------------------------------------
	int life = 3;
	int points = 0;
	//----fonctions------------------------------------------
	void move(float dx, float dy, float delta) override {
		float px = Image.x;
		float py = Image.y;
		const float longueur = std::sqrt(dx * dx + dy * dy);
		if (longueur == 0.0f)
		{
			return;
		}
		px += dx / longueur * entity::vitesse * delta * 200;
		py += dy / longueur * entity::vitesse * delta * 200;
		if (px < 0) px = 0;
		if (py < 140) py = 140;
		if (px > 800 - Image.w) px = 800 - Image.w;
		if (py > 460 - Image.h) py = 460 - Image.h;
		Image.x = px;
		Image.y = py;
	};                                                                                                                                      
};

