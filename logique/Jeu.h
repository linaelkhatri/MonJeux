#pragma once
#include "Chronometre.h"
#include "Joueur.h"
#include "Stage.h"
#include <array>
#include <random>
#include <string>
#include <vector>

enum class Etat { EnCours, Pause, Victoire, TempsEcoule, Inactif };

// Resultat du dernier stage gagne (pour l'ecran de victoire)
struct Resultat {
    bool fait = false;
    int score = 0;
    int bonus = 0;          // points du bonus de rapidite (0 si perdu)
    float temps = 0.f;      // secondes
};

// Applique les regles. Aucune dependance a SFML.
class Jeu {
public:
    Jeu();
    bool demarrerStage(int index);
    void mettreAJour(float secondes);
    void basculerPause();
    void quitterStage() { etat_ = Etat::Inactif; }

    void selectionner(int index);
    bool demanderIndice();
    bool utiliserAmpoule();
    bool ampouleDisponible();
    float tempsEcoule();
    bool bonusRapiditeObtenu();     // vrai si le bonus de rapidite est (encore) gagne
    bool proposer(const std::string& reponse);
    bool bonusGagne() const { return bonusGagne_; }
    const Resultat& resultat(int stage) const { return resultats_.at(stage); }
    void effacerResultats() { for (auto& r : resultats_) r = Resultat(); }

    Etat etat() const { return etat_; }
    int score() const { return score_; }
    int ampoules() const { return ampoules_; }
    int motSelectionne() const { return selection_; }
    int stageCourant() const { return courant_; }
    float tempsRestant() const { return chrono_.restant(); }
    Stage& stage() { return stages_.at(courant_); }
    const Stage& infoStage(int i) const { return stages_.at(i); }
    bool stageDisponible(int i) const;
    Joueur& joueur() { return joueur_; }
private:
    MotMystere& mot() { return stage().mots().at(selection_); }
    void terminer(Etat fin);

    std::vector<Stage> stages_;
    Joueur joueur_;
    Chronometre chrono_;
    Etat etat_ = Etat::Inactif;
    int courant_ = 0;
    int selection_ = 0;
    int score_ = 0;
    int ampoules_ = 3;
    bool bonusGagne_ = false;
    std::array<Resultat, Joueur::NB_STAGES> resultats_{};
    std::mt19937 hasard_{std::random_device{}()};
};
