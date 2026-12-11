#pragma once
#include "entity.h"
class ennemy : public entity
{
public:
	ennemy(float x, float y) : entity(x, y, 30, 30) {}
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
		if (py >= 400)
		{
			ennemy::Down = true;
		}
		else if (py <= 0)
		{
			ennemy::Down = false;
		}
		if (px >= 760)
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

