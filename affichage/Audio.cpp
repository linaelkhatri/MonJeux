#include "Audio.h"

namespace {
constexpr float FACTEUR_MUSIQUE = 0.5f;            // la musique reste discrete derriere le jeu
const char* const FICHIERS[] = {"victoire_stage.ogg", "victoire_finale.ogg", "defaite.ogg", "bravo.ogg"};
}

void Audio::charger(const std::string& dossier) {
    musiqueChargee_ = musique_.openFromFile(dossier + "/musique_fond.ogg");
    if (musiqueChargee_) musique_.setLooping(true);
    for (int i = 0; i < NB; ++i)
        if (tampons_[i].loadFromFile(dossier + "/" + FICHIERS[i])) sons_[i].emplace(tampons_[i]);
}

void Audio::appliquer(const Reglages& reglages) {
    reglages_ = reglages;
    if (musiqueChargee_)
        musique_.setVolume(reglages_.musique ? reglages_.volumeMusique * FACTEUR_MUSIQUE : 0.f);
    for (auto& son : sons_)
        if (son) son->setVolume(reglages_.effets ? static_cast<float>(reglages_.volumeEffets) : 0.f);
}

void Audio::demarrerMusique() {
    if (musiqueChargee_) { musique_.play(); musiquePausee_ = false; }
}

void Audio::jouer(Effet effet) {
    auto& son = sons_[static_cast<int>(effet)];
    if (!son || !reglages_.effets) return;
    if (effet != Effet::Bravo && musiqueChargee_ && !musiquePausee_) {   // jingle : la musique se tait
        musique_.pause();
        musiquePausee_ = true;
    }
    son->stop();
    son->play();
}

void Audio::reprendreMusique() {
    for (int i = 0; i < 3; ++i) if (sons_[i]) sons_[i]->stop();          // coupe un jingle encore en cours
    if (musiqueChargee_ && musiquePausee_) { musique_.play(); musiquePausee_ = false; }
}
