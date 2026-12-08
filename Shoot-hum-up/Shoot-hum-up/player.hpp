#pragma once
#include "entity.h"
class player : public entity
{
public:
	int life = 3;
	void move(float dx, float dy, float delta) override {
		const float longueur = std::sqrt(dx * dx + dy * dy);
		px += dx / longueur * entity::vitesse * delta;
		py += dy / longueur * entity::vitesse * delta;
	};                                                                                                                                      
};

