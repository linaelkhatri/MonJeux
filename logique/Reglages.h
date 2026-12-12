#pragma once
#include <algorithm>
#include <fstream>
#include <string>

// Reglages du jeu (son et affichage). Aucune dependance a SFML.
class Reglages {
public:
    bool musique = true;
    bool effets = true;
    int volumeMusique = 70;     // 0 a 100
    int volumeEffets = 80;      // 0 a 100
    bool pleinEcran = false;

    void reinitialiser() { *this = Reglages(); }

    bool sauvegarder(const std::string& fichier) const {
        std::ofstream f(fichier);
        f << musique << ' ' << effets << ' ' << volumeMusique << ' '
          << volumeEffets << ' ' << pleinEcran;
        return f.good();
    }
    // Un fichier absent ou abime ne modifie rien
    bool charger(const std::string& fichier) {
        std::ifstream f(fichier);
        int m, e, vm, ve, p;
        if (!(f >> m >> e >> vm >> ve >> p)) return false;
        musique = m != 0; effets = e != 0; pleinEcran = p != 0;
        volumeMusique = std::clamp(vm, 0, 100);
        volumeEffets = std::clamp(ve, 0, 100);
        return true;
    }
};
