#pragma once
#include <vector>
class bullet
{
public:
	bullet(int x, int y) : Image{ x, y, 10, 10 } {}
	std::vector<bullet> Balls;
	bullet(float x, float y) : Image{ x, y, 10, 10 } {}
	SDL_FRect Image = { 1, 1, 10, 10 };
	float vitesse = 1.0f;
	void move(float delta) {
		Image.x += vitesse * delta * 100;
	}
};

