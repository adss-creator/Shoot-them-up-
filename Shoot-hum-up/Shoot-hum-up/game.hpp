#include <algorithm>
#include "SDL3_image/SDL_image.h"
#include <string>
#include <cmath>
#include <iostream>
#include "affichage.hpp"

float HWindth = 800;
float WWindth = 460;

struct Zone {
    double x, y, largeur, hauteur;
};

struct Jeu {
    static constexpr Zone zone{ 20, 140, 220, 320 };
};
