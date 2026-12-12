#pragma once
#include "Reglages.h"
#include <SFML/Audio.hpp>
#include <optional>
#include <string>

// Son du jeu : musique classique en boucle, jingles de victoire / echec et petit son du "Bravo".
// Si un fichier est absent, le jeu fonctionne quand meme, sans ce son.
class Audio {
public:
    enum class Effet { VictoireStage, VictoireFinale, Defaite, Bravo };

    void charger(const std::string& dossier);
    void appliquer(const Reglages& reglages);      // musique/effets actifs et volumes
    void demarrerMusique();
    void jouer(Effet effet);                       // un jingle coupe la musique le temps qu'il joue
    void reprendreMusique();                       // appele quand on quitte l'ecran de victoire / d'echec
private:
    static constexpr int NB = 4;
    sf::Music musique_;
    sf::SoundBuffer tampons_[NB];
    std::optional<sf::Sound> sons_[NB];
    bool musiqueChargee_ = false;
    bool musiquePausee_ = false;
    Reglages reglages_;
};
