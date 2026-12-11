#pragma once
#include "entity.h"
#include <SDL3_image/SDL_image.h>
class player : public entity
{
public:
	//----constructeur---------------------------------------
	player(float x, float y) : entity(x, y, 600, 250 , 10.0f) {}
	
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
		Image.x = px;
		Image.y = py;
	};                                                                                                                                      
};

