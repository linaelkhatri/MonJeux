#pragma once
#include "Grille.h"
#include <string>
#include <utility>
#include <vector>

// Un stage : un theme, une grille et ses mots.
class Stage {
public:
    Stage(std::string theme, float duree) : theme_(std::move(theme)), duree_(duree) {}

    bool ajouterMot(const MotMystere& mot) {
        if (!grille_.placer(mot)) return false;
        mots_.push_back(mot);
        return true;
    }
    // Bonus de rapidite : des points en plus si le stage est fini avant "secondes"
    void definirBonusRapidite(int points, float secondes) { bonusPoints_ = points; bonusSeuil_ = secondes; }
    int bonusPoints() const { return bonusPoints_; }
    float bonusSeuil() const { return bonusSeuil_; }
    const std::string& theme() const { return theme_; }
    float duree() const { return duree_; }
    Grille& grille() { return grille_; }
    std::vector<MotMystere>& mots() { return mots_; }

    bool tousTrouves() const {
        for (const auto& m : mots_) if (!m.trouve()) return false;
        return !mots_.empty();
    }
    int nombreMots() const { return static_cast<int>(mots_.size()); }
    int nombreTrouves() const {
        int n = 0;
        for (const auto& m : mots_) if (m.trouve()) ++n;
        return n;
    }
    void reinitialiser() {
        grille_.cacherTout();
        for (auto& m : mots_) m.reinitialiser();
    }
private:
    std::string theme_;
    float duree_;
    int bonusPoints_ = 0;
    float bonusSeuil_ = 0.f;
    Grille grille_;
    std::vector<MotMystere> mots_;
};
