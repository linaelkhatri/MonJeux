#pragma once

// Une case de la grille. Elle peut etre partagee par deux mots.
class Case {
public:
    explicit Case(char lettre = ' ') : lettre_(lettre) {}
    char lettre() const { return lettre_; }
    bool visible() const { return visible_; }
    void reveler() { visible_ = true; }
    void cacher() { visible_ = false; }
private:
    char lettre_;
    bool visible_ = false;
};
