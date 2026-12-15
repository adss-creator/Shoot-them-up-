#pragma once
#include "entity.h"
class ennemy : public entity
{
public:
	int type = 1;
	ennemy(float x, float y, int enemyType) : entity(x, y, 30, 30, 5.0f), type(enemyType) {}
	bool Down = true;
	bool AToucherGauche = false;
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

