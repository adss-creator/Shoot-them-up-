#pragma once

#include <algorithm>
#include <sstream>
#include <string>
#include <vector>
#include <SDL3/SDL.h>

struct Spawn
{
    int vague;
    int type;
    float x;
    float y;
    float vitesse;
    float largeurEnnemi;
    float hauteurEnnemi;
    float delay;
};

std::vector<Spawn> chargerVagues(const std::string& nomFichier);