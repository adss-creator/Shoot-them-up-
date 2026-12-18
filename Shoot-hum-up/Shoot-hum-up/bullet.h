#pragma once
#include "entity.h"
#include "game.hpp"
class bullet :
    public entity
{
public:
	bullet(float x, float y, bool isPlayerBullet) : entity(x, y, 10, 10, 2.0f,0), playerBullet(isPlayerBullet) {}

	bool playerBullet = true;

	void move(float dx, float dy, float delta) override {
		float px = Image.x;
		const float longueur = std::sqrt(dx * dx + dy * dy);
		if (longueur == 0.0f)
		{
			return;
		}
		if (playerBullet) {
			px += dx / longueur * entity::vitesse * delta * 200;
		}
		else {
			px -= dx / longueur * entity::vitesse * delta * 200;
		}
		Image.x = px;
	};
};

