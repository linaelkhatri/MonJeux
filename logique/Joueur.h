#pragma once
#include <algorithm>
#include <array>
#include <fstream>
#include <string>

// Progression du joueur : meilleur score par stage et stages debloques.
class Joueur {
public:
    static constexpr int NB_STAGES = 6;

    int meilleurScore(int stage) const { return meilleurs_.at(stage); }
    int stagesDebloques() const { return debloques_; }

    void enregistrer(int stage, int score, bool reussi) {
        meilleurs_.at(stage) = std::max(meilleurs_.at(stage), score);
        if (reussi) debloques_ = std::max(debloques_, std::min(stage + 2, NB_STAGES));
    }
    bool sauvegarder(const std::string& fichier) const {
        std::ofstream f(fichier);
        f << debloques_;
        for (int s : meilleurs_) f << ' ' << s;
        return f.good();
    }
    // Un fichier absent ou abime ne modifie rien
    bool charger(const std::string& fichier) {
        std::ifstream f(fichier);
        int d = 0;
        std::array<int, NB_STAGES> m{};
        if (!(f >> d) || d < 1 || d > NB_STAGES) return false;
        for (int& s : m) if (!(f >> s) || s < 0) return false;
        debloques_ = d;
        meilleurs_ = m;
        return true;
    }
private:
    std::array<int, NB_STAGES> meilleurs_{};
    int debloques_ = 1;
};
