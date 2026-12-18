#pragma once
#include "game.hpp"
#include "bullet.h"
#include <vector>
#include "entity.h"
class ennemy : public entity
{
public:
	int type = 1;
	ennemy(float x, float y, int enemyType) : entity(x, y, 30, 30, 5.0f), type(enemyType) {}
	bool Down = true;
	bool AToucherGauche = false;
	int fireload = 0;

	void move(float dx, float dy, float delta, std::vector<bullet>& a){
		float px = Image.x;
		float py = Image.y;
		fireload++;
		if (fireload >= 100) {
			fireload = 0;
			a.emplace_back(Image.x + Image.w - 50, Image.y + Image.h / 2, false);
		};
		
		if (life <= 0)
		{
			return;
		}
		if (AToucherGauche)
		{
			px += -1.0f / 1.0f * ennemy::vitesse * delta * 100;
			if (!ennemy::Down)
			{
				py += 1.0f / 1.0f * ennemy::vitesse * delta * 100;
			}
			else
			{
				py += -1.0f / 1.0f * ennemy::vitesse * delta * 100;
			}
		}
		else
		{
			px += 1.0f / 1.0f * ennemy::vitesse * delta * 100;
			if (!ennemy::Down)
			{
				py += 1.0f / 1.0f * ennemy::vitesse * delta * 100;
			}
			else
			{
				py += -1.0f / 1.0f * ennemy::vitesse * delta * 100;
			}
		}
		if (py >= 450)
		{
			ennemy::Down = true;
		}
		else if (py <= 160.0)
		{
			ennemy::Down = false;
		}
		if (px >= 750)
		{
			ennemy::AToucherGauche = true;
		}
		else if (px <= 60)
		{
			ennemy::AToucherGauche = false;
		}

		
		Image.x = px;
		Image.y = py;
	};
};

