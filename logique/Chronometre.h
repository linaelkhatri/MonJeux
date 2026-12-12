#pragma once
#include <algorithm>

// Compte a rebours. Il avance uniquement quand on appelle avancer().
class Chronometre {
public:
    void demarrer(float duree) { restant_ = duree; pause_ = false; actif_ = true; }
    void avancer(float secondes) {
        if (actif_ && !pause_) restant_ = std::max(0.f, restant_ - secondes);
    }
    void mettreEnPause() { pause_ = true; }
    void reprendre() { pause_ = false; }
    void arreter() { actif_ = false; }
    bool enPause() const { return pause_; }
    bool termine() const { return restant_ <= 0.f; }
    float restant() const { return restant_; }
private:
    float restant_ = 0.f;
    bool pause_ = false;
    bool actif_ = false;
};
