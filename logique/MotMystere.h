#pragma once
#include <string>
#include <utility>
#include <vector>

enum class Direction { Horizontal, Vertical };

struct Position { int ligne; int colonne; };

// Un mot, ses indices (2 ou 3) et sa place dans la grille.
class MotMystere {
public:
    MotMystere(int numero, std::string texte, Position depart, Direction direction,
               std::vector<std::string> indices)
        : numero_(numero), texte_(std::move(texte)), depart_(depart),
          direction_(direction), indices_(std::move(indices)) {}

    int numero() const { return numero_; }
    const std::string& texte() const { return texte_; }
    int longueur() const { return static_cast<int>(texte_.size()); }
    Position depart() const { return depart_; }
    Direction direction() const { return direction_; }

    // Position de la i-eme lettre du mot
    Position position(int i) const {
        if (direction_ == Direction::Horizontal)
            return {depart_.ligne, depart_.colonne + i};
        return {depart_.ligne + i, depart_.colonne};
    }

    const std::string& indice(int i) const { return indices_.at(i); }
    int nombreIndices() const { return static_cast<int>(indices_.size()); }
    int indicesAffiches() const { return indicesAffiches_; }
    bool afficherIndiceSuivant() {
        if (indicesAffiches_ >= nombreIndices()) return false;
        ++indicesAffiches_;
        return true;
    }

    bool trouve() const { return trouve_; }
    void marquerTrouve() { trouve_ = true; }
    bool ampouleUtilisee() const { return ampouleUtilisee_; }
    void noterAmpoule() { ampouleUtilisee_ = true; }

    void reinitialiser() {
        indicesAffiches_ = 0;
        trouve_ = false;
        ampouleUtilisee_ = false;
    }
private:
    int numero_;
    std::string texte_;
    Position depart_;
    Direction direction_;
    std::vector<std::string> indices_;
    int indicesAffiches_ = 0;
    bool trouve_ = false;
    bool ampouleUtilisee_ = false;
};
