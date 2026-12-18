#include "wave.h"

#include <fstream>

std::vector<Spawn> chargerVagues(const std::string& nomFichier)
{
    std::vector<Spawn> vagues;
    std::ifstream fichier(nomFichier);

    if (!fichier)
    {
        return vagues;
    }

    std::string ligne;
    while (std::getline(fichier, ligne))
    {
        std::istringstream flux(ligne);
        Spawn spawn{};

        if (flux >> spawn.vague
            >> spawn.type
            >> spawn.x
            >> spawn.y
            >> spawn.vitesse
            >> spawn.largeurEnnemi
            >> spawn.hauteurEnnemi
            >> spawn.delay)
        {
            vagues.push_back(spawn);
        }
    }

    return vagues;
}