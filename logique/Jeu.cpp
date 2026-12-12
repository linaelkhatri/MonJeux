#include "Jeu.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {
Stage creerStage1() {
    Stage s("Voyage autour du monde", 4 * 60.f);
    s.definirBonusRapidite(50, 2 * 60.f);       // +50 points si fini en moins de 2 minutes
    const auto H = Direction::Horizontal;
    const auto V = Direction::Vertical;
    const MotMystere mots[] = {
        {1, "HOTEL",  {3, 0}, H, {"Chambre", "Réception", "Hébergement"}},
        {2, "BILLET", {1, 4}, V, {"Guichet", "File d'attente", "Réservation"}},
        {3, "SAHARA", {1, 0}, V, {"Chameau", "Dunes", "Désert"}},
        {4, "BAGAGE", {1, 4}, H, {"Valise", "Poids", "Enregistrement"}},
        {5, "PARIS",  {0, 7}, V, {"Capitale", "Européenne", "Croissant"}},
        {6, "BATEAU", {6, 2}, H, {"Port", "Océan", "Capitaine"}},
    };
    for (const auto& m : mots)
        if (!s.ajouterMot(m)) throw std::logic_error("Grille incorrecte : " + m.texte());
    return s;
}

Stage creerStage2() {
    Stage s("Corps humain", 4 * 60.f);
    const auto H = Direction::Horizontal;
    const auto V = Direction::Vertical;
    const MotMystere mots[] = {
        {1, "CERVEAU", {0, 0}, H, {"Réflexion", "Mémoire", "Idées"}},
        {2, "ESTOMAC", {0, 4}, V, {"Repas", "Acide", "Digestion"}},
        {3, "POUMON",  {3, 0}, H, {"Respiration", "Air", "Oxygène"}},
        {4, "LANGUE",  {5, 3}, H, {"Goût", "Parler", "Saveur"}},
        {5, "MUSCLE",  {0, 8}, V, {"Force", "Mouvement", "Os"}},
        {6, "COEUR",   {2, 1}, V, {"Sang", "Battement", "Sentiment"}},
    };
    for (const auto& m : mots)
        if (!s.ajouterMot(m)) throw std::logic_error("Grille incorrecte : " + m.texte());
    s.definirBonusRapidite(50, 2 * 60.f);       // +50 points si fini en moins de 2 minutes
    return s;
}

Stage creerStage3() {
    Stage s("Intelligence artificielle", 4 * 60.f);
    const auto H = Direction::Horizontal;
    const auto V = Direction::Vertical;
    const MotMystere mots[] = {
        {1, "ALGORITHME",   {7, 1},  H, {"Instruction", "Résolution", "Programmation"}},
        {2, "LANGAGE",      {1, 10}, V, {"Python", "Java", "C++"}},
        {3, "LOGICIEL",     {0, 2},  V, {"Application", "Ordinateur", "Installation"}},
        {4, "PROGRAMME",    {5, 5},  H, {"Code", "Compilation", "Exécution"}},
        {5, "ROBOT",        {1, 1},  H, {"Machine", "Bras", "Moteur"}},
        {6, "RAISONNEMENT", {3, 0},  H, {"Réflexion", "Logique", "Penser"}},
    };
    for (const auto& m : mots)
        if (!s.ajouterMot(m)) throw std::logic_error("Grille incorrecte : " + m.texte());
    s.definirBonusRapidite(50, 2 * 60.f);       // +50 points si fini en moins de 2 minutes
    return s;
}
}

Jeu::Jeu() {
    stages_.push_back(creerStage1());
    stages_.push_back(creerStage2());
    stages_.push_back(creerStage3());
    // Stages 4 a 6 : grilles a construire
    for (const char* theme : {"Sport et compétition",
             "Inventions qui ont changé le monde", "Mythologie et religion"})
        stages_.emplace_back(theme, 4 * 60.f);
}

bool Jeu::stageDisponible(int i) const {
    return i >= 0 && i < static_cast<int>(stages_.size())
        && i < joueur_.stagesDebloques()
        && stages_[i].nombreMots() > 0;
}

bool Jeu::demarrerStage(int index) {
    if (!stageDisponible(index)) return false;
    courant_ = index;
    stage().reinitialiser();
    score_ = 0;
    ampoules_ = 3;
    bonusGagne_ = false;
    selection_ = 0;
    chrono_.demarrer(stage().duree());
    etat_ = Etat::EnCours;
    return true;
}

void Jeu::mettreAJour(float secondes) {
    if (etat_ != Etat::EnCours) return;
    chrono_.avancer(secondes);
    if (chrono_.termine()) terminer(Etat::TempsEcoule);
}

void Jeu::basculerPause() {
    if (etat_ == Etat::EnCours) { chrono_.mettreEnPause(); etat_ = Etat::Pause; }
    else if (etat_ == Etat::Pause) { chrono_.reprendre(); etat_ = Etat::EnCours; }
}

void Jeu::selectionner(int index) {
    if (etat_ == Etat::EnCours && index >= 0 && index < static_cast<int>(stage().mots().size()))
        selection_ = index;
}

bool Jeu::demanderIndice() {
    return etat_ == Etat::EnCours && !mot().trouve() && mot().afficherIndiceSuivant();
}

// L'ampoule sert quand tous les indices du mot sont affiches (2 ou 3 selon le mot)
bool Jeu::ampouleDisponible() {
    return etat_ == Etat::EnCours && ampoules_ > 0 && !mot().trouve()
        && mot().indicesAffiches() >= mot().nombreIndices()
        && stage().grille().aLettreCachee(mot());
}

bool Jeu::utiliserAmpoule() {
    if (!ampouleDisponible()) return false;
    if (!stage().grille().revelerUneLettre(mot(), hasard_())) return false;
    --ampoules_;
    mot().noterAmpoule();
    score_ = std::max(0, score_ - 30);   // le score reste positif ou nul
    return true;
}

bool Jeu::proposer(const std::string& reponse) {
    if (etat_ != Etat::EnCours || mot().trouve()) return false;
    std::string r = reponse;
    for (char& c : r)
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if (r != mot().texte()) return false;

    mot().marquerTrouve();
    stage().grille().revelerMot(mot());
    score_ += 100;
    if (!mot().ampouleUtilisee()) score_ += 10;
    if (stage().tousTrouves()) {
        score_ += 20;                    // bonus : fini avant la fin du temps
        bonusGagne_ = bonusRapiditeObtenu();
        if (bonusGagne_) score_ += stage().bonusPoints();
        terminer(Etat::Victoire);
    }
    return true;
}

// Temps ecoule depuis le debut du stage (la pause ne compte pas)
float Jeu::tempsEcoule() { return stage().duree() - chrono_.restant(); }

// Vrai tant que le bonus de rapidite peut encore etre gagne
bool Jeu::bonusRapiditeObtenu() {
    return stage().bonusPoints() > 0 && tempsEcoule() <= stage().bonusSeuil();
}

void Jeu::terminer(Etat fin) {
    if (fin == Etat::Victoire)
        resultats_.at(courant_) = {true, score_, bonusGagne_ ? stage().bonusPoints() : 0, tempsEcoule()};
    chrono_.arreter();
    etat_ = fin;
    joueur_.enregistrer(courant_, score_, fin == Etat::Victoire);
}
