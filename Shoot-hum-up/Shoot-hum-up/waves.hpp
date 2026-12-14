#pragma once

#include <algorithm>
#include <sstream>
#include <string>
#include <vector>
#include <SDL3/SDL.h>

struct Spawn {  // secondes depuis le debut de la partie
    float x;
    float y;
    float vitesse;
};

std::vector<Spawn> chargerVagues(const std::string& nomFichier);