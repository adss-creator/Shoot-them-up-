#pragma once
#include "entity.h"
#include "bullet.h"
class ennemy : public entity
{
public:
	ennemy(float x, float y) : entity(x, y, 30, 30, 5.0f) {}
	bool Down = true;
	bool AToucherGauche = false;

	void fire(std::vector<bullet>& Balls) override{
		if (loadFire >= 6) {
			loadFire = 0;
			Balls.emplace_back(entity::Image.x - 8, entity::Image.y + entity::Image.h / 2);
		}
		else {
			loadFire++;
		}
	};


	void move(float dx, float dy, float delta) override {
		float px = Image.x;
		float py = Image.y;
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
		if (py >= 1050)
		{
			ennemy::Down = true;
		}
		else if (py <= 22.0)
		{
			ennemy::Down = false;
		}
		if (px >= 1900)
		{
			ennemy::AToucherGauche = true;
		}
		else if (px <= 230)
		{
			ennemy::AToucherGauche = false;
		}

		
		Image.x = px;
		Image.y = py;
	};
};

