#pragma once
#include "Case.h"
#include "MotMystere.h"
#include <map>
#include <utility>
#include <vector>

// La grille possede les cases. Seules les cases utiles existent,
// ce qui donne une forme irreguliere.
class Grille {
public:
    // Renvoie false si une lettre est en conflit avec un mot deja place.
    bool placer(const MotMystere& mot) {
        for (int i = 0; i < mot.longueur(); ++i) {
            const Case* c = trouverCase(mot.position(i));
            if (c && c->lettre() != mot.texte()[i]) return false;
        }
        for (int i = 0; i < mot.longueur(); ++i)
            cases_.emplace(cle(mot.position(i)), Case(mot.texte()[i]));
        return true;
    }
    Case* trouverCase(Position p) {
        auto it = cases_.find(cle(p));
        return it == cases_.end() ? nullptr : &it->second;
    }
    void revelerMot(const MotMystere& mot) {
        for (int i = 0; i < mot.longueur(); ++i)
            trouverCase(mot.position(i))->reveler();
    }
    // Vrai s'il reste au moins une lettre cachee dans le mot
    bool aLettreCachee(const MotMystere& mot) {
        for (int i = 0; i < mot.longueur(); ++i)
            if (!trouverCase(mot.position(i))->visible()) return true;
        return false;
    }
    // Revele UNE lettre cachee du mot, choisie avec le nombre aleatoire donne
    bool revelerUneLettre(const MotMystere& mot, unsigned aleatoire) {
        std::vector<Case*> cachees;
        for (int i = 0; i < mot.longueur(); ++i) {
            Case* c = trouverCase(mot.position(i));
            if (!c->visible()) cachees.push_back(c);
        }
        if (cachees.empty()) return false;
        cachees[aleatoire % cachees.size()]->reveler();
        return true;
    }
    void cacherTout() { for (auto& paire : cases_) paire.second.cacher(); }
    const std::map<std::pair<int, int>, Case>& cases() const { return cases_; }
private:
    static std::pair<int, int> cle(Position p) { return {p.ligne, p.colonne}; }
    std::map<std::pair<int, int>, Case> cases_;
};
