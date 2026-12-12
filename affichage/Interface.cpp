#include "Interface.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>

namespace {
const char* const SAUVEGARDE = "sauvegarde.txt";
const char* const FICHIER_REGLAGES = "reglages.txt";

const sf::Color BRUN(70, 40, 12);              // texte sur le parchemin
const sf::Color OR(255, 222, 130);             // texte dore

// Ecran Parametres : abscisses et ordonnees des commandes (fenetre 1280x720)
constexpr float CMD_X = 664.f;                 // debut des commandes
constexpr float GLISSIERE_L = 280.f;           // longueur d'une glissiere
constexpr float LIGNE_MUSIQUE = 246.f, LIGNE_VOL_MUSIQUE = 316.f, LIGNE_EFFETS = 385.f,
                LIGNE_VOL_EFFETS = 452.f, LIGNE_PLEIN_ECRAN = 518.f;

// Ecran de jeu : zones mesurees sur l'image 1600x900, converties en 1280x720 (x 0.8)
sf::FloatRect z(float x, float y, float w, float h) {
    return {{x * 0.8f, y * 0.8f}, {w * 0.8f, h * 0.8f}};
}

// Une mise en page par stage : les zones de l'image (1280x720)
struct Page {
    sf::FloatRect score, temps, pause, grille, ampoules, utiliser, valeur, quitter, valider, effacer;
    std::array<sf::FloatRect, 3> cartes;
    std::array<sf::Vector2f, 3> cercles;
    std::array<sf::FloatRect, 26> touches;      // les 26 touches du clavier de l'image
    bool progression = false;                   // barre "n / 6 mots trouves" (stage 2)
    sf::FloatRect piste, texteProgression;
    sf::Color eclairage;                        // ajoute aux cartes d'indices 2 et 3 pour les eclairer
    bool bonus = false;                         // case du bas a droite : bonus au lieu du meilleur score
};

constexpr float TOUCHES_1[26][4] = {
    {514.f, 684.f, 60.f, 62.f},
    {573.f, 684.f, 60.f, 62.f},
    {632.f, 684.f, 60.f, 62.f},
    {690.f, 684.f, 60.f, 62.f},
    {748.f, 684.f, 60.f, 62.f},
    {807.f, 684.f, 60.f, 62.f},
    {866.f, 684.f, 60.f, 62.f},
    {924.f, 684.f, 60.f, 62.f},
    {982.f, 684.f, 60.f, 62.f},
    {1041.f, 684.f, 60.f, 62.f},
    {1100.f, 684.f, 60.f, 62.f},
    {1158.f, 684.f, 60.f, 62.f},
    {1216.f, 684.f, 60.f, 62.f},
    {514.f, 748.f, 60.f, 62.f},
    {573.f, 748.f, 60.f, 62.f},
    {632.f, 748.f, 60.f, 62.f},
    {690.f, 748.f, 60.f, 62.f},
    {748.f, 748.f, 60.f, 62.f},
    {807.f, 748.f, 60.f, 62.f},
    {866.f, 748.f, 60.f, 62.f},
    {924.f, 748.f, 60.f, 62.f},
    {982.f, 748.f, 60.f, 62.f},
    {1041.f, 748.f, 60.f, 62.f},
    {1100.f, 748.f, 60.f, 62.f},
    {1158.f, 748.f, 60.f, 62.f},
    {1216.f, 748.f, 60.f, 62.f}};
constexpr float TOUCHES_3[26][4] = {
    {510.f, 676.f, 61.f, 64.f},
    {569.f, 676.f, 61.f, 64.f},
    {627.f, 676.f, 61.f, 64.f},
    {685.f, 676.f, 61.f, 64.f},
    {743.f, 676.f, 61.f, 64.f},
    {802.f, 676.f, 61.f, 64.f},
    {860.f, 676.f, 61.f, 64.f},
    {918.f, 676.f, 61.f, 64.f},
    {976.f, 676.f, 61.f, 64.f},
    {1035.f, 676.f, 61.f, 64.f},
    {1093.f, 676.f, 61.f, 64.f},
    {1151.f, 676.f, 61.f, 64.f},
    {1209.f, 676.f, 61.f, 64.f},
    {510.f, 737.f, 61.f, 64.f},
    {569.f, 737.f, 61.f, 64.f},
    {627.f, 737.f, 61.f, 64.f},
    {685.f, 737.f, 61.f, 64.f},
    {743.f, 737.f, 61.f, 64.f},
    {802.f, 737.f, 61.f, 64.f},
    {860.f, 737.f, 61.f, 64.f},
    {918.f, 737.f, 61.f, 64.f},
    {976.f, 737.f, 61.f, 64.f},
    {1035.f, 737.f, 61.f, 64.f},
    {1093.f, 737.f, 61.f, 64.f},
    {1151.f, 737.f, 61.f, 64.f},
    {1209.f, 737.f, 61.f, 64.f}};
constexpr float TOUCHES_2[26][4] = {
    {482.f, 678.f, 58.f, 60.f},
    {538.f, 678.f, 58.f, 60.f},
    {594.f, 678.f, 58.f, 60.f},
    {651.f, 678.f, 58.f, 60.f},
    {708.f, 678.f, 58.f, 60.f},
    {764.f, 678.f, 58.f, 60.f},
    {820.f, 678.f, 58.f, 60.f},
    {877.f, 678.f, 58.f, 60.f},
    {934.f, 678.f, 58.f, 60.f},
    {990.f, 678.f, 58.f, 60.f},
    {1046.f, 678.f, 58.f, 60.f},
    {1103.f, 678.f, 58.f, 60.f},
    {1160.f, 678.f, 58.f, 60.f},
    {482.f, 737.f, 58.f, 60.f},
    {538.f, 737.f, 58.f, 60.f},
    {594.f, 737.f, 58.f, 60.f},
    {651.f, 737.f, 58.f, 60.f},
    {708.f, 737.f, 58.f, 60.f},
    {764.f, 737.f, 58.f, 60.f},
    {820.f, 737.f, 58.f, 60.f},
    {877.f, 737.f, 58.f, 60.f},
    {934.f, 737.f, 58.f, 60.f},
    {990.f, 737.f, 58.f, 60.f},
    {1046.f, 737.f, 58.f, 60.f},
    {1103.f, 737.f, 58.f, 60.f},
    {1160.f, 737.f, 58.f, 60.f}};

Page creerPage(const float (&t)[26][4]) {
    Page p;
    for (int i = 0; i < 26; ++i) p.touches[i] = z(t[i][0], t[i][1], t[i][2], t[i][3]);
    return p;
}

Page creerPage1() {
    Page p = creerPage(TOUCHES_1);
    p.score = z(158, 48, 195, 46);     p.temps = z(1314, 48, 142, 46);   p.pause = z(1490, 30, 80, 80);
    p.grille = z(505, 200, 742, 398);  p.ampoules = z(1482, 324, 60, 42); p.utiliser = z(1347, 375, 193, 62);
    p.valeur = z(1440, 690, 92, 44);   p.quitter = z(48, 792, 252, 76);  p.valider = z(1305, 790, 270, 80);
    p.effacer = z(1130, 626, 150, 36);
    p.cartes = {z(45, 205, 383, 93), z(45, 308, 383, 90), z(45, 408, 383, 89)};
    p.cercles = {sf::Vector2f(64.f, 200.8f), sf::Vector2f(64.f, 281.6f), sf::Vector2f(64.f, 362.4f)};
    p.eclairage = sf::Color(22, 28, 15);
    return p;
}

Page creerPage2() {
    Page p = creerPage(TOUCHES_2);
    p.score = z(138, 46, 210, 50);     p.temps = z(1316, 48, 142, 46);   p.pause = z(1488, 30, 84, 84);
    p.grille = z(505, 212, 600, 385);  p.ampoules = z(1503, 312, 52, 42); p.utiliser = z(1365, 365, 205, 67);
    p.valeur = z(1422, 690, 142, 55);  p.quitter = z(40, 790, 318, 85);  p.valider = z(1285, 790, 300, 90);
    p.effacer = z(1150, 630, 130, 34);
    p.cartes = {z(25, 200, 415, 90), z(25, 303, 415, 87), z(25, 397, 415, 88)};
    p.cercles = {sf::Vector2f(57.6f, 196.f), sf::Vector2f(51.2f, 277.6f), sf::Vector2f(52.8f, 354.4f)};
    p.eclairage = sf::Color(88, 82, 36);
    p.progression = true;
    p.piste = z(612, 845, 335, 22);    p.texteProgression = z(970, 842, 185, 28);
    p.bonus = true;
    return p;
}

Page creerPage3() {
    Page p = creerPage(TOUCHES_3);
    p.score = z(155, 50, 190, 46);     p.temps = z(1316, 50, 142, 46);   p.pause = z(1488, 30, 84, 84);
    p.grille = z(505, 205, 760, 395);  p.ampoules = z(1498, 314, 56, 44); p.utiliser = z(1355, 367, 210, 65);
    p.valeur = z(1422, 688, 138, 50);  p.quitter = z(40, 790, 318, 90);  p.valider = z(1295, 790, 290, 90);
    p.effacer = z(1150, 628, 130, 34);
    p.cartes = {z(28, 198, 412, 92), z(28, 302, 412, 90), z(28, 397, 412, 90)};
    p.cercles = {sf::Vector2f(58.4f, 196.f), sf::Vector2f(55.2f, 279.2f), sf::Vector2f(56.8f, 355.2f)};
    p.eclairage = sf::Color(41, 42, 6);
    p.progression = true;
    p.piste = z(645, 842, 300, 22);    p.texteProgression = z(978, 838, 190, 30);
    p.bonus = true;
    return p;
}

// Ecran "Jeu en pause" : image 1376x768 -> fenetre 1280x720
sf::FloatRect zp(float x, float y, float w, float h) {
    const float k = 1280.f / 1376.f;
    return {{x * k, y * k}, {w * k, h * k}};
}
const sf::FloatRect Z_OUI = zp(385, 495, 295, 57), Z_NON = zp(697, 495, 290, 57);
const sf::FloatRect Z_REPRENDRE = zp(495, 340, 390, 80), Z_QUITTER_PAUSE = zp(495, 445, 390, 80);

// Ecran "Comment jouer ?" : les 3 boutons du bas
const sf::FloatRect Z_AIDE_PRECEDENT = z(310, 812, 285, 70), Z_AIDE_RETOUR = z(665, 812, 305, 70),
                    Z_AIDE_SUIVANT = z(1030, 812, 262, 70);

// Ecrans de victoire : place des 3 valeurs (score, temps, bonus) et des 3 boutons
struct PageVictoire {
    float x;                       // debut des valeurs
    float lignes[3];               // centre vertical de chaque ligne
    unsigned taille;
    sf::FloatRect boutons[3];      // Retour au menu / Rejouer / Continuer (ou Quitter)
};
// Ecrans de defaite : score et mots trouves, puis 3 boutons (Reessayer / Recommencer / Retour au menu)
const PageVictoire DEFAITES[3] = {
    {1118.f * 0.8f, {493.f * 0.8f, 567.f * 0.8f, 0.f}, 30,
     {z(105, 760, 450, 120), z(585, 760, 455, 120), z(1070, 760, 445, 120)}},
    {1022.f * 0.8f, {493.f * 0.8f, 567.f * 0.8f, 0.f}, 30,
     {z(95, 760, 455, 120), z(580, 760, 455, 120), z(1060, 760, 445, 120)}},
    {934.f * 0.8f, {467.f * 0.8f, 504.f * 0.8f, 0.f}, 22,
     {z(435, 592, 240, 68), z(690, 592, 280, 68), z(995, 592, 255, 68)}},
};
const PageVictoire VICTOIRES[3] = {
    {920.f * 0.8f, {478.f * 0.8f, 553.f * 0.8f, 627.f * 0.8f}, 30,
     {z(75, 750, 490, 125), z(585, 750, 480, 125), z(1100, 750, 440, 125)}},
    {900.f * 0.8f, {478.f * 0.8f, 553.f * 0.8f, 627.f * 0.8f}, 30,
     {z(68, 750, 490, 125), z(575, 750, 480, 125), z(1090, 750, 450, 125)}},
    {868.f * 0.8f, {480.f * 0.8f, 529.f * 0.8f, 581.f * 0.8f}, 27,
     {z(80, 640, 420, 95), z(530, 640, 440, 95), z(1025, 635, 500, 100)}},
};
std::string horloge(float secondes) {            // 00:MM:SS
    const int s = static_cast<int>(std::lround(secondes));
    char t[16];
    std::snprintf(t, sizeof t, "00:%02d:%02d", s / 60, s % 60);
    return t;
}

// Une page par stage ; les stages 4 a 6 reprendront celle du stage 3 en attendant leur image
int numeroImage(int stage) { return std::min(stage, 2); }
const Page& page(int stage) {
    static const Page pages[3] = {creerPage1(), creerPage2(), creerPage3()};
    return pages[numeroImage(stage)];
}
sf::Vector2f centre(const sf::FloatRect& r) { return {r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f}; }

// Ecran Selection : une carte par stage (3 cartes visibles)
constexpr int NB_CARTES = 3;
sf::FloatRect zoneCarte(int i) { return {{60.f + 400.f * i, 196.f}, {362.f, 412.f}}; }
sf::FloatRect zoneJouer(int i) {
    if (i == 0) return {{132.f, 528.f}, {224.f, 66.f}};
    return {{523.f + 400.f * (i - 1), 534.f}, {243.f, 53.f}};
}
}

Interface::Interface(Jeu& jeu) : jeu_(jeu) {}

bool Interface::initialiser() {
    bool police = false;
    for (const char* f : {"C:/Windows/Fonts/georgiab.ttf", "C:/Windows/Fonts/georgia.ttf",
                          "C:/Windows/Fonts/arial.ttf"}) {
        if (police_.openFromFile(f)) { police = true; break; }
    }
    if (!police) return false;

    reglages_.charger(FICHIER_REGLAGES);
    audio_.charger("ressources/audio");
    audio_.appliquer(reglages_);
    audio_.demarrerMusique();                   // musique classique pendant tout le jeu
    creerFenetre(reglages_.pleinEcran);
    // Si une image est absente, le jeu demarre quand meme avec un fond uni
    accueilCharge_ = fondAccueil_.loadFromFile("ressources/accueil.png");
    menuCharge_ = fondMenu_.loadFromFile("ressources/menu_mots_croises.jpg");
    parametresCharge_ = fondParametres_.loadFromFile("ressources/parametres.jpg");
    selectionCharge_ = fondSelection_.loadFromFile("ressources/selection.jpg");
    confirmationChargee_ = fondConfirmation_.loadFromFile("ressources/quitter.jpg");
    if (confirmationChargee_) fondConfirmation_.setSmooth(true);
    pauseCharge_ = fondPause_.loadFromFile("ressources/pause.jpg");
    if (pauseCharge_) fondPause_.setSmooth(true);
    aideCharge_ = fondAide_.loadFromFile("ressources/aide.jpg");
    if (aideCharge_) fondAide_.setSmooth(true);
    stageCharge_[0] = fondStage_[0].loadFromFile("ressources/stage1.jpg");
    stageCharge_[1] = fondStage_[1].loadFromFile("ressources/stage2.jpg");
    stageCharge_[2] = fondStage_[2].loadFromFile("ressources/stage3.jpg");
    for (int i = 0; i < 3; ++i) {
        victoireCharge_[i] = fondVictoire_[i].loadFromFile("ressources/victoire_" + std::to_string(i + 1) + ".jpg");
        if (victoireCharge_[i]) fondVictoire_[i].setSmooth(true);
        defaiteCharge_[i] = fondDefaite_[i].loadFromFile("ressources/defaite_" + std::to_string(i + 1) + ".jpg");
        if (defaiteCharge_[i]) fondDefaite_[i].setSmooth(true);
    }
    carteChargee_[0] = carteOuverte_[0].loadFromFile("ressources/carte2_ouverte.jpg");
    carteChargee_[1] = carteOuverte_[1].loadFromFile("ressources/carte3_ouverte.jpg");
    if (accueilCharge_) fondAccueil_.setSmooth(true);
    if (menuCharge_) fondMenu_.setSmooth(true);
    if (parametresCharge_) fondParametres_.setSmooth(true);
    if (selectionCharge_) fondSelection_.setSmooth(true);
    for (int i = 0; i < 3; ++i) if (stageCharge_[i]) fondStage_[i].setSmooth(true);
    for (int i = 0; i < 2; ++i) if (carteChargee_[i]) carteOuverte_[i].setSmooth(true);
    jeu_.joueur().charger(SAUVEGARDE);
    return true;
}

// (Re)cree la fenetre : 1280x720 normale, ou plein ecran.
void Interface::creerFenetre(bool pleinEcran) {
    if (pleinEcran)
        fenetre_.create(sf::VideoMode::getDesktopMode(), "MonJeux", sf::State::Fullscreen);
    else
        fenetre_.create(sf::VideoMode({1280u, 720u}), "MonJeux",
                        sf::Style::Titlebar | sf::Style::Close, sf::State::Windowed);
    fenetre_.setFramerateLimit(60);
    ajusterVue();
}

// Le jeu est dessine en 1280x720 ; en plein ecran on garde les proportions (bandes noires).
void Interface::ajusterVue() {
    const sf::Vector2u t = fenetre_.getSize();
    const float ecran = static_cast<float>(t.x) / static_cast<float>(t.y);
    const float jeu = 1280.f / 720.f;
    sf::View vue(sf::FloatRect({0.f, 0.f}, {1280.f, 720.f}));
    if (ecran > jeu) {
        const float l = jeu / ecran;
        vue.setViewport(sf::FloatRect({(1.f - l) / 2.f, 0.f}, {l, 1.f}));
    } else {
        const float h = ecran / jeu;
        vue.setViewport(sf::FloatRect({0.f, (1.f - h) / 2.f}, {1.f, h}));
    }
    fenetre_.setView(vue);
}

sf::Vector2f Interface::souris() const {
    return fenetre_.mapPixelToCoords(sf::Mouse::getPosition(fenetre_));
}

void Interface::executer() {
    sf::Clock horloge;
    while (fenetre_.isOpen()) {
        gererEvenements();
        const float dt = horloge.restart().asSeconds();
        if (annonceTemps_ > 0.f) annonceTemps_ -= dt;
        if (glisseur_ >= 0) mettreAJourGlisseur();
        const Etat avant = jeu_.etat();
        jeu_.mettreAJour(dt);
        if (avant != Etat::TempsEcoule && jeu_.etat() == Etat::TempsEcoule) {
            jeu_.joueur().sauvegarder(SAUVEGARDE);
            if (ecran_ == Ecran::Partie) {                 // le temps est ecoule : ecran de defaite
                stageDefaite_ = jeu_.stageCourant();
                scoreDefaite_ = jeu_.score();
                trouvesDefaite_ = jeu_.stage().nombreTrouves();
                totalDefaite_ = jeu_.stage().nombreMots();
                saisie_.clear();
                ecran_ = Ecran::Defaite;
            }
        }
        if (fenetre_.isOpen()) dessiner();
    }
}

void Interface::gererEvenements() {
    while (const auto evenement = fenetre_.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre_.close();
        } else if (evenement->is<sf::Event::Resized>()) {
            ajusterVue();
        } else if (const auto* clic = evenement->getIf<sf::Event::MouseButtonPressed>()) {
            if (clic->button == sf::Mouse::Button::Left)
                gererClic(fenetre_.mapPixelToCoords(clic->position));
        } else if (const auto* saisie = evenement->getIf<sf::Event::TextEntered>()) {
            gererSaisie(saisie->unicode);
        } else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            if (touche->code == sf::Keyboard::Key::Escape) {
                if (ecran_ == Ecran::Partie) jeu_.basculerPause();
                else if (ecran_ == Ecran::Parametres || ecran_ == Ecran::Selection)
                    ecran_ = Ecran::Menu;
                else if (ecran_ == Ecran::Aide || ecran_ == Ecran::ConfirmerQuitter) ecran_ = Ecran::Menu;
                else if (ecran_ == Ecran::Defaite) { jeu_.quitterStage(); ecran_ = Ecran::Menu; }
                else if (ecran_ == Ecran::Victoire) { jeu_.quitterStage(); ecran_ = Ecran::Menu; }
            }
        }
    }
}

// Vrai si le joueur a deja une progression (un stage debloque ou un score)
bool Interface::aProgression() {
    if (jeu_.joueur().stagesDebloques() > 1) return true;
    for (int i = 0; i < Joueur::NB_STAGES; ++i)
        if (jeu_.joueur().meilleurScore(i) > 0) return true;
    return false;
}

// Entre dans l'ecran de jeu (le 1er indice du 1er mot est donne)
void Interface::entrerPartie(int index) {
    ecran_ = Ecran::Partie;
    saisie_.clear();
    jeu_.demanderIndice();
    (void)index;
}

// Continuer : relance le dernier stage debloque
void Interface::continuerPartie() {
    for (int i = Joueur::NB_STAGES - 1; i >= 0; --i) {
        if (jeu_.demarrerStage(i)) { entrerPartie(i); return; }
    }
}

// Lance un stage depuis l'ecran de selection, ou explique pourquoi c'est impossible
void Interface::lancerStage(int index) {
    if (index >= jeu_.joueur().stagesDebloques()) {
        annoncer("Termine d'abord le stage " + std::to_string(index) + ".");
    } else if (!jeu_.demarrerStage(index)) {
        annoncer("Ce stage arrive bientôt.");
    } else {
        entrerPartie(index);
    }
}

// Selectionne un mot : son premier indice apparait tout de suite
void Interface::choisirMot(int index) {
    jeu_.selectionner(index);
    saisie_.clear();
    jeu_.demanderIndice();            // sans effet si un indice est deja affiche
}

// Apres une bonne reponse : passe au prochain mot pas encore trouve
void Interface::motSuivant() {
    const auto& mots = jeu_.stage().mots();
    const int n = static_cast<int>(mots.size());
    for (int k = 1; k <= n; ++k) {
        const int i = (jeu_.motSelectionne() + k) % n;
        if (!mots[i].trouve()) { choisirMot(i); return; }
    }
}

void Interface::ajouterLettre(char lettre) {
    if (ecran_ != Ecran::Partie || jeu_.etat() != Etat::EnCours) return;
    const MotMystere& m = jeu_.stage().mots().at(jeu_.motSelectionne());
    if (!m.trouve() && static_cast<int>(saisie_.size()) < m.longueur()) saisie_ += lettre;
}

void Interface::annoncer(const std::string& texte) {
    annonce_ = texte;
    annonceTemps_ = 2.5f;
}

void Interface::ouvrirParametres() {
    brouillon_ = reglages_;                      // on modifie une copie, validee par Appliquer
    glisseur_ = -1;
    ecran_ = Ecran::Parametres;
}

void Interface::appliquerReglages() {
    const bool changementEcran = brouillon_.pleinEcran != reglages_.pleinEcran;
    reglages_ = brouillon_;
    reglages_.sauvegarder(FICHIER_REGLAGES);
    audio_.appliquer(reglages_);
    if (changementEcran) creerFenetre(reglages_.pleinEcran);
    annoncer("Réglages appliqués.");
}

// Pendant un glissement, la valeur suit la souris
void Interface::mettreAJourGlisseur() {
    if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) { glisseur_ = -1; return; }
    const float t = (souris().x - CMD_X) / GLISSIERE_L;
    const int valeur = std::clamp(static_cast<int>(std::lround(t * 100.f)), 0, 100);
    (glisseur_ == 0 ? brouillon_.volumeMusique : brouillon_.volumeEffets) = valeur;
}

void Interface::gererClicMenu(sf::Vector2f p) {
    if (jouer_.contient(p)) {
        ecran_ = Ecran::Selection;
    } else if (continuer_.contient(p)) {
        if (aProgression()) continuerPartie();
        else annoncer("Aucune partie à continuer : commence avec Jouer.");
    } else if (commentJouer_.contient(p)) {
        ecran_ = Ecran::Aide;
    } else if (parametres_.contient(p)) {
        ouvrirParametres();
    } else if (quitter_.contient(p)) {
        ecran_ = Ecran::ConfirmerQuitter;               // on demande confirmation avant de fermer
    }
}

void Interface::gererClicParametres(sf::Vector2f p) {
    const auto dans = [&](float cy) {
        return sf::FloatRect({CMD_X - 10.f, cy - 24.f}, {GLISSIERE_L + 20.f, 48.f}).contains(p);
    };
    if (dans(LIGNE_MUSIQUE)) brouillon_.musique = !brouillon_.musique;
    else if (dans(LIGNE_EFFETS)) brouillon_.effets = !brouillon_.effets;
    else if (dans(LIGNE_PLEIN_ECRAN)) brouillon_.pleinEcran = !brouillon_.pleinEcran;
    else if (dans(LIGNE_VOL_MUSIQUE)) { glisseur_ = 0; mettreAJourGlisseur(); }
    else if (dans(LIGNE_VOL_EFFETS)) { glisseur_ = 1; mettreAJourGlisseur(); }
    else if (reinitialiser_.contient(p)) { brouillon_.reinitialiser(); annoncer("Valeurs par défaut (clique sur Appliquer)."); }
    else if (appliquer_.contient(p)) appliquerReglages();
    else if (retourParametres_.contient(p)) ecran_ = Ecran::Menu;   // les changements non appliques sont abandonnes
}

void Interface::gererClicSelection(sf::Vector2f p) {
    if (retourSelection_.contient(p)) { ecran_ = Ecran::Menu; return; }
    for (int i = 0; i < NB_CARTES; ++i)
        if (zoneCarte(i).contains(p)) { lancerStage(i); return; }
}

void Interface::gererClic(sf::Vector2f p) {
    if (ecran_ == Ecran::Accueil) {
        if (demarrer_.contient(p)) ecran_ = Ecran::Menu;
        return;
    }
    if (ecran_ == Ecran::Menu) { gererClicMenu(p); return; }
    if (ecran_ == Ecran::Parametres) { gererClicParametres(p); return; }
    if (ecran_ == Ecran::Selection) { gererClicSelection(p); return; }
    if (ecran_ == Ecran::Victoire) { gererClicVictoire(p); return; }
    if (ecran_ == Ecran::Defaite) { gererClicDefaite(p); return; }
    if (ecran_ == Ecran::ConfirmerQuitter) {
        if (Z_OUI.contains(p)) fenetre_.close();
        else if (Z_NON.contains(p)) ecran_ = Ecran::Menu;
        return;
    }
    if (ecran_ == Ecran::Aide) {
        if (Z_AIDE_PRECEDENT.contains(p) || Z_AIDE_RETOUR.contains(p)) ecran_ = Ecran::Menu;
        else if (Z_AIDE_SUIVANT.contains(p)) ecran_ = Ecran::Selection;     // la suite : choisir un stage
        return;
    }

    gererClicPartie(p);
}

// Boutons de l'ecran de victoire. Au dernier stage : fin de l'aventure.
void Interface::gererClicVictoire(sf::Vector2f p) {
    const int i = std::min(stageVictoire_, 2);
    const PageVictoire& v = VICTOIRES[i];
    const bool fin = i == 2;
    if (v.boutons[0].contains(p)) {                         // Retour au menu
        jeu_.quitterStage();
        ecran_ = Ecran::Menu;
    } else if (v.boutons[1].contains(p)) {                  // Rejouer ce stage / l'aventure
        if (fin) { jeu_.effacerResultats(); lancerStage(0); }
        else lancerStage(stageVictoire_);
    } else if (v.boutons[2].contains(p)) {                  // Continuer / Quitter le jeu
        if (fin) fenetre_.close();
        else lancerStage(stageVictoire_ + 1);
    }
}

// Boutons de l'ecran de defaite
void Interface::gererClicDefaite(sf::Vector2f p) {
    const PageVictoire& d = DEFAITES[std::min(stageDefaite_, 2)];
    if (d.boutons[0].contains(p) || d.boutons[1].contains(p)) {   // Reessayer / Recommencer le stage
        lancerStage(stageDefaite_);
    } else if (d.boutons[2].contains(p)) {                         // Retour au menu
        jeu_.quitterStage();
        ecran_ = Ecran::Menu;
    }
}

void Interface::gererClicPartie(sf::Vector2f p) {
    const Page& pg = page(jeu_.stageCourant());
    const Etat etat = jeu_.etat();
    if (etat == Etat::Victoire || etat == Etat::TempsEcoule) {   // ecrans de fin provisoires
        jeu_.quitterStage();
        ecran_ = Ecran::Selection;
        return;
    }
    if (etat == Etat::Pause) {                                    // ecran "Jeu en pause"
        if (Z_REPRENDRE.contains(p)) jeu_.basculerPause();
        else if (Z_QUITTER_PAUSE.contains(p)) { jeu_.quitterStage(); ecran_ = Ecran::Menu; }
        return;
    }
    // Le bouton Quitter / Retour du stage et le bouton Pause ouvrent tous deux l'ecran de pause
    if (pg.quitter.contains(p) || pg.pause.contains(p)) { jeu_.basculerPause(); return; }
    if (etat != Etat::EnCours) return;

    if (pg.valider.contains(p)) { valider(); return; }
    if (pg.effacer.contains(p)) { if (!saisie_.empty()) saisie_.pop_back(); return; }
    if (pg.utiliser.contains(p)) {
        if (jeu_.utiliserAmpoule()) annoncer("Une lettre est révélée : −30 points.");
        else if (jeu_.ampoules() == 0) annoncer("Plus d'ampoule.");
        else annoncer("Révèle d'abord tous les indices du mot.");
        return;
    }
    for (int i = 0; i < 26; ++i)
        if (pg.touches[i].contains(p)) { ajouterLettre(static_cast<char>('A' + i)); return; }

    // Clic sur un indice : on revele le suivant
    const MotMystere& m = jeu_.stage().mots().at(jeu_.motSelectionne());
    for (int k = 0; k < 3; ++k) {
        if (pg.cartes[k].contains(p)) {
            if (k == m.indicesAffiches()) jeu_.demanderIndice();
            return;
        }
    }

    // Clic sur la grille. Sur un croisement, un 2e clic change de mot.
    calculerGeometrie();
    auto& mots = jeu_.stage().mots();
    const int n = static_cast<int>(mots.size());
    const float cote = pasGrille_ - 4.f;
    for (int k = 1; k <= n; ++k) {
        const int i = (jeu_.motSelectionne() + k) % n;
        for (int j = 0; j < mots[i].longueur(); ++j) {
            if (sf::FloatRect(coin(mots[i].position(j)) + sf::Vector2f{2.f, 2.f}, {cote, cote}).contains(p)) {
                choisirMot(i);
                return;
            }
        }
    }
}

void Interface::gererSaisie(char32_t c) {
    if (ecran_ != Ecran::Partie || jeu_.etat() != Etat::EnCours) return;
    if (c == 8) {                                   // Retour arriere
        if (!saisie_.empty()) saisie_.pop_back();
    } else if (c == 13) {                           // Entree
        valider();
    } else if ((c >= U'a' && c <= U'z') || (c >= U'A' && c <= U'Z')) {
        if (c >= U'a') c -= 32;                     // en majuscule
        ajouterLettre(static_cast<char>(c));
    }
}

void Interface::valider() {
    if (saisie_.empty()) { annoncer("Tape d'abord ta réponse."); return; }
    if (jeu_.proposer(saisie_)) {
        annoncer("Bravo !");
        if (jeu_.etat() != Etat::Victoire) audio_.jouer(Audio::Effet::Bravo);   // petit son du mot trouve
        if (jeu_.etat() == Etat::Victoire) {
            jeu_.joueur().sauvegarder(SAUVEGARDE);
            stageVictoire_ = jeu_.stageCourant();
            ecran_ = Ecran::Victoire;
        } else {
            motSuivant();
        }
    } else {
        annoncer("Ce n'est pas le bon mot. Essaie encore.");
    }
    saisie_.clear();
}

void Interface::ecrire(const std::string& texte, sf::Vector2f p, unsigned taille, sf::Color couleur) {
    sf::Text t(police_, utf8(texte), taille);
    t.setPosition(p);
    t.setFillColor(couleur);
    fenetre_.draw(t);
}

// Texte centre horizontalement sur centreX
void Interface::ecrireCentre(const std::string& texte, float centreX, float y, unsigned taille,
                             sf::Color couleur) {
    sf::Text t(police_, utf8(texte), taille);
    t.setFillColor(couleur);
    const sf::FloatRect b = t.getLocalBounds();
    t.setPosition({centreX - (b.position.x + b.size.x / 2.f), y});
    fenetre_.draw(t);
}

sf::Vector2f Interface::coin(Position p) const {
    return {origineGrille_.x + p.colonne * pasGrille_, origineGrille_.y + p.ligne * pasGrille_};
}

// Calcule la taille des cases pour que toute la grille tienne dans le cadre de l'image
void Interface::calculerGeometrie() {
    const Page& pg = page(jeu_.stageCourant());
    int lmin = 1000, lmax = -1000, cmin = 1000, cmax = -1000;
    for (const auto& [cle, c] : jeu_.stage().grille().cases()) {
        lmin = std::min(lmin, cle.first);  lmax = std::max(lmax, cle.first);
        cmin = std::min(cmin, cle.second); cmax = std::max(cmax, cle.second);
    }
    const int lignes = lmax - lmin + 1, colonnes = cmax - cmin + 1;
    pasGrille_ = std::min({pg.grille.size.x / colonnes, pg.grille.size.y / lignes, 58.f});
    origineGrille_ = {pg.grille.position.x + (pg.grille.size.x - colonnes * pasGrille_) / 2.f - cmin * pasGrille_,
                      pg.grille.position.y + (pg.grille.size.y - lignes * pasGrille_) / 2.f - lmin * pasGrille_};
}

// Coupe un texte en lignes de largeur maximale donnee
std::vector<std::string> Interface::couper(const std::string& texte, float largeur, unsigned taille) {
    std::vector<std::string> lignes;
    std::string courante, mot;
    const auto largeurDe = [&](const std::string& t) {
        sf::Text m(police_, utf8(t), taille);
        return m.getLocalBounds().size.x;
    };
    for (std::size_t i = 0; i <= texte.size(); ++i) {
        if (i < texte.size() && texte[i] != ' ') { mot += texte[i]; continue; }
        const std::string essai = courante.empty() ? mot : courante + " " + mot;
        if (!courante.empty() && largeurDe(essai) > largeur) { lignes.push_back(courante); courante = mot; }
        else courante = essai;
        mot.clear();
    }
    if (!courante.empty()) lignes.push_back(courante);
    return lignes;
}

// Jingles : victoire d'un stage, victoire finale, echec. La musique reprend en quittant ces ecrans.
void Interface::majAudio() {
    if (ecran_ == ecranAudio_) return;
    if (ecran_ == Ecran::Victoire)
        audio_.jouer(stageVictoire_ >= 2 ? Audio::Effet::VictoireFinale : Audio::Effet::VictoireStage);
    else if (ecran_ == Ecran::Defaite)
        audio_.jouer(Audio::Effet::Defaite);
    else if (ecranAudio_ == Ecran::Victoire || ecranAudio_ == Ecran::Defaite)
        audio_.reprendreMusique();
    ecranAudio_ = ecran_;
}

void Interface::dessiner() {
    majAudio();
    fenetre_.clear(sf::Color::Black);               // bandes noires en plein ecran
    if (ecran_ == Ecran::Accueil) dessinerAccueil();
    else if (ecran_ == Ecran::Menu) dessinerMenu();
    else if (ecran_ == Ecran::Parametres) dessinerParametres();
    else if (ecran_ == Ecran::Selection) dessinerSelection();
    else if (ecran_ == Ecran::Victoire) dessinerVictoire();
    else if (ecran_ == Ecran::Aide) dessinerAide();
    else if (ecran_ == Ecran::Defaite) dessinerDefaite();
    else if (ecran_ == Ecran::ConfirmerQuitter) dessinerConfirmation();
    else dessinerPartie();
    dessinerAnnonce();
    fenetre_.display();
}

// Petit message temporaire, en bas de n'importe quel ecran
void Interface::dessinerAnnonce() {
    if (annonceTemps_ <= 0.f) return;
    sf::RectangleShape bandeau({620.f, 38.f});
    bandeau.setPosition({330.f, 676.f});
    bandeau.setFillColor(sf::Color(0, 0, 0, 200));
    fenetre_.draw(bandeau);
    ecrireCentre(annonce_, 640.f, 686.f, 19, sf::Color::White);
}

// Dessine une image a la taille de la fenetre (1600x900 -> 1280x720).
// opacite 255 = image normale ; plus petit = image assombrie.
void Interface::dessinerFond(const sf::Texture& image, bool chargee, unsigned opacite) {
    if (!chargee) {
        sf::RectangleShape secours({1280.f, 720.f});    // secours : fond bleu nuit
        secours.setFillColor(sf::Color(14, 28, 64));
        fenetre_.draw(secours);
        return;
    }
    sf::Sprite fond(image);
    const sf::Vector2f t(image.getSize());
    fond.setScale({1280.f / t.x, 720.f / t.y});
    fenetre_.draw(fond);
    if (opacite < 255) {
        sf::RectangleShape voile({1280.f, 720.f});
        voile.setFillColor(sf::Color(0, 0, 0, static_cast<std::uint8_t>(255 - opacite)));
        fenetre_.draw(voile);
    }
}

// Premiere interface : l'image avec le bouton START
void Interface::dessinerAccueil() {
    dessinerFond(fondAccueil_, accueilCharge_, 255);
    eclairer(demarrer_, souris(), true);
    if (!accueilCharge_) {                           // secours sans image
        ecrire("MonJeux", {540.f, 200.f}, 48, sf::Color::White);
        demarrer_.dessiner(fenetre_, police_);
    }
}

// Eclaire legerement un bouton de l'image quand la souris passe dessus
void Interface::eclairer(const Bouton& bouton, sf::Vector2f souris, bool actif) {
    if (!actif || !bouton.contient(souris)) return;
    sf::RectangleShape lueur(bouton.taille());
    lueur.setPosition(bouton.position());
    lueur.setFillColor(sf::Color(255, 255, 255, 45));
    fenetre_.draw(lueur);
}

void Interface::eclairerZone(const sf::FloatRect& zone, sf::Vector2f pos) {
    if (!zone.contains(pos)) return;
    sf::RectangleShape lueur(zone.size);
    lueur.setPosition(zone.position);
    lueur.setFillColor(sf::Color(255, 255, 255, 45));
    fenetre_.draw(lueur);
}

// Deuxieme interface : le menu des mots croises
void Interface::dessinerMenu() {
    dessinerFond(fondMenu_, menuCharge_, 255);
    const sf::Vector2f pos = souris();
    const bool peutContinuer = aProgression();

    // Continuer est grise dans l'image : on l'eclaircit quand il est utilisable
    if (peutContinuer) {
        sf::RectangleShape clair(continuer_.taille());
        clair.setPosition(continuer_.position());
        clair.setFillColor(sf::Color(255, 215, 120, 60));
        fenetre_.draw(clair);
    }
    eclairer(jouer_, pos, true);
    eclairer(continuer_, pos, peutContinuer);
    eclairer(commentJouer_, pos, true);
    eclairer(parametres_, pos, true);
    eclairer(quitter_, pos, true);

    if (!menuCharge_) {                              // secours sans image
        ecrire("MonJeux : mots croisés", {440.f, 120.f}, 40, sf::Color::White);
        jouer_.dessiner(fenetre_, police_);
        continuer_.dessiner(fenetre_, police_, peutContinuer);
        commentJouer_.dessiner(fenetre_, police_);
        parametres_.dessiner(fenetre_, police_);
        quitter_.dessiner(fenetre_, police_);
    }
}

// Interrupteur : pastille a gauche = desactive, a droite = active
void Interface::dessinerInterrupteur(float cy, bool actif) {
    sf::RectangleShape fond({100.f, 38.f});
    fond.setPosition({CMD_X, cy - 19.f});
    fond.setFillColor(actif ? sf::Color(70, 150, 70) : sf::Color(125, 100, 75));
    fond.setOutlineThickness(3.f);
    fond.setOutlineColor(sf::Color(90, 55, 15));
    fenetre_.draw(fond);

    sf::CircleShape bouton(14.f);
    bouton.setOrigin({14.f, 14.f});
    bouton.setPosition({CMD_X + (actif ? 100.f - 21.f : 21.f), cy});
    bouton.setFillColor(sf::Color(255, 244, 214));
    bouton.setOutlineThickness(2.f);
    bouton.setOutlineColor(sf::Color(90, 55, 15));
    fenetre_.draw(bouton);

    ecrire(actif ? "Activé" : "Désactivé", {CMD_X + 118.f, cy - 15.f}, 24, BRUN);
}

// Glissiere de 0 a 100 avec sa valeur ecrite a droite
void Interface::dessinerGlisseur(float cy, int valeur, bool actif) {
    const std::uint8_t opacite = actif ? 255 : 110;
    sf::RectangleShape piste({GLISSIERE_L, 10.f});
    piste.setPosition({CMD_X, cy - 5.f});
    piste.setFillColor(sf::Color(120, 80, 35, opacite));
    fenetre_.draw(piste);

    const float x = CMD_X + GLISSIERE_L * valeur / 100.f;
    sf::RectangleShape rempli({x - CMD_X, 10.f});
    rempli.setPosition({CMD_X, cy - 5.f});
    rempli.setFillColor(sf::Color(214, 140, 30, opacite));
    fenetre_.draw(rempli);

    sf::CircleShape poignee(14.f);
    poignee.setOrigin({14.f, 14.f});
    poignee.setPosition({x, cy});
    poignee.setFillColor(sf::Color(255, 244, 214, opacite));
    poignee.setOutlineThickness(3.f);
    poignee.setOutlineColor(sf::Color(90, 55, 15, opacite));
    fenetre_.draw(poignee);

    ecrire(std::to_string(valeur) + " %", {CMD_X + GLISSIERE_L + 28.f, cy - 15.f}, 24,
           actif ? BRUN : sf::Color(70, 40, 12, 120));
}

// Troisieme interface : les parametres
void Interface::dessinerParametres() {
    if (parametresCharge_) {
        dessinerFond(fondParametres_, true, 255);
    } else {                                         // secours sans image
        sf::RectangleShape papier({1280.f, 720.f});
        papier.setFillColor(sf::Color(244, 194, 124));
        fenetre_.draw(papier);
        ecrire("Paramètres", {520.f, 40.f}, 40, BRUN);
        ecrire("Musique :", {120.f, LIGNE_MUSIQUE - 15.f}, 24, BRUN);
        ecrire("Volume musique :", {120.f, LIGNE_VOL_MUSIQUE - 15.f}, 24, BRUN);
        ecrire("Effets sonores :", {120.f, LIGNE_EFFETS - 15.f}, 24, BRUN);
        ecrire("Volume effets :", {120.f, LIGNE_VOL_EFFETS - 15.f}, 24, BRUN);
        ecrire("Plein écran :", {120.f, LIGNE_PLEIN_ECRAN - 15.f}, 24, BRUN);
        reinitialiser_.dessiner(fenetre_, police_);
        appliquer_.dessiner(fenetre_, police_);
        retourParametres_.dessiner(fenetre_, police_);
    }

    dessinerInterrupteur(LIGNE_MUSIQUE, brouillon_.musique);
    dessinerGlisseur(LIGNE_VOL_MUSIQUE, brouillon_.volumeMusique, brouillon_.musique);
    dessinerInterrupteur(LIGNE_EFFETS, brouillon_.effets);
    dessinerGlisseur(LIGNE_VOL_EFFETS, brouillon_.volumeEffets, brouillon_.effets);
    dessinerInterrupteur(LIGNE_PLEIN_ECRAN, brouillon_.pleinEcran);

    const sf::Vector2f pos = souris();
    eclairer(reinitialiser_, pos, true);
    eclairer(appliquer_, pos, true);
    eclairer(retourParametres_, pos, true);
}

// Quatrieme interface : la selection des stages
void Interface::dessinerSelection() {
    dessinerFond(fondSelection_, selectionCharge_, 255);
    const sf::Vector2f pos = souris();
    const int debloques = jeu_.joueur().stagesDebloques();

    for (int i = 0; i < NB_CARTES; ++i) {
        const bool ouvert = i < debloques;
        const sf::FloatRect carte = zoneCarte(i);
        const sf::FloatRect jouer = zoneJouer(i);

        if (!selectionCharge_) {                     // secours sans image
            Bouton(carte.position, carte.size, std::to_string(i + 1) + ". " + jeu_.infoStage(i).theme())
                .dessiner(fenetre_, police_, ouvert);
        } else if (i > 0 && ouvert && carteChargee_[i - 1]) {
            // carte debloquee : on remplace le cadenas et le panneau "Debloque apres..."
            sf::Sprite pastille(carteOuverte_[i - 1]);
            pastille.setPosition({(i == 1 ? 600.f : 1100.f) * 0.8f, 540.f * 0.8f});
            pastille.setScale({0.8f, 0.8f});
            fenetre_.draw(pastille);

            const float cx = jouer.position.x + jouer.size.x / 2.f;
            const float cy = jouer.position.y + jouer.size.y / 2.f;
            sf::ConvexShape triangle(3);
            triangle.setPoint(0, {0.f, 0.f});
            triangle.setPoint(1, {0.f, 24.f});
            triangle.setPoint(2, {20.f, 12.f});
            triangle.setPosition({cx - 62.f, cy - 12.f});
            triangle.setFillColor(OR);
            fenetre_.draw(triangle);
            ecrire("Jouer", {cx - 28.f, cy - 19.f}, 32, OR);
        }

        if (!ouvert) continue;

        // survol : liseré dore autour de la carte
        if (carte.contains(pos)) {
            sf::RectangleShape lisere(carte.size);
            lisere.setPosition(carte.position);
            lisere.setFillColor(sf::Color(255, 255, 255, 18));
            lisere.setOutlineThickness(3.f);
            lisere.setOutlineColor(sf::Color(255, 215, 90, 230));
            fenetre_.draw(lisere);
        }
        // record sous la carte
        if (jeu_.joueur().meilleurScore(i) > 0)
            ecrireCentre("Record : " + std::to_string(jeu_.joueur().meilleurScore(i)),
                         carte.position.x + carte.size.x / 2.f, 614.f, 20, OR);
    }
    eclairer(retourSelection_, pos, true);
    if (!selectionCharge_) retourSelection_.dessiner(fenetre_, police_);
}

// Indices du mot choisi, sur les trois cartes de gauche
// Ecran "Etes-vous sur de quitter ?" : Oui ferme le jeu, Non revient au menu
void Interface::dessinerConfirmation() {
    dessinerFond(fondConfirmation_, confirmationChargee_, 255);
    const sf::Vector2f pos = souris();
    eclairerZone(Z_OUI, pos);
    eclairerZone(Z_NON, pos);
    if (!confirmationChargee_) {                       // secours sans image
        ecrireCentre("Êtes-vous sûr de quitter ?", 640.f, 250.f, 36, OR);
        Bouton(Z_OUI.position, Z_OUI.size, "Oui").dessiner(fenetre_, police_);
        Bouton(Z_NON.position, Z_NON.size, "Non").dessiner(fenetre_, police_);
    }
}

// Ecran "Jeu en pause" : Reprendre ou Quitter vers le menu
void Interface::dessinerPause() {
    dessinerFond(fondPause_, pauseCharge_, 255);
    const sf::Vector2f pos = souris();
    eclairerZone(Z_REPRENDRE, pos);
    eclairerZone(Z_QUITTER_PAUSE, pos);
    if (!pauseCharge_) {                               // secours sans image
        ecrireCentre("JEU EN PAUSE", 640.f, 120.f, 44, OR);
        Bouton(Z_REPRENDRE.position, Z_REPRENDRE.size, "Reprendre").dessiner(fenetre_, police_);
        Bouton(Z_QUITTER_PAUSE.position, Z_QUITTER_PAUSE.size, "Quitter").dessiner(fenetre_, police_);
    }
}

// Ecran "Comment jouer ?" : une image, trois boutons
void Interface::dessinerAide() {
    dessinerFond(fondAide_, aideCharge_, 255);
    const sf::Vector2f pos = souris();
    for (const auto* zone : {&Z_AIDE_PRECEDENT, &Z_AIDE_RETOUR, &Z_AIDE_SUIVANT}) eclairerZone(*zone, pos);
    if (!aideCharge_) {                                // secours sans image
        ecrireCentre("Comment jouer ?", 640.f, 60.f, 40, sf::Color::White);
        ecrireCentre("Trouve les mots, utilise les indices et les ampoules.", 640.f, 200.f, 22, sf::Color::White);
        Bouton(Z_AIDE_PRECEDENT.position, Z_AIDE_PRECEDENT.size, "Précédent").dessiner(fenetre_, police_);
        Bouton(Z_AIDE_RETOUR.position, Z_AIDE_RETOUR.size, "Retour au menu").dessiner(fenetre_, police_);
        Bouton(Z_AIDE_SUIVANT.position, Z_AIDE_SUIVANT.size, "Suivant").dessiner(fenetre_, police_);
    }
}

// Ecran de defaite : "Temps ecoule !" avec le score et le nombre de mots trouves
void Interface::dessinerDefaite() {
    const int i = std::min(stageDefaite_, 2);
    const PageVictoire& d = DEFAITES[i];
    dessinerFond(fondDefaite_[i], defaiteCharge_[i], 255);
    ecrire(std::to_string(scoreDefaite_), {d.x, d.lignes[0] - d.taille * 0.7f}, d.taille, OR);
    ecrire(std::to_string(trouvesDefaite_) + " / " + std::to_string(totalDefaite_),
           {d.x, d.lignes[1] - d.taille * 0.7f}, d.taille, OR);

    const sf::Vector2f pos = souris();
    for (const auto& b : d.boutons) eclairerZone(b, pos);
    if (!defaiteCharge_[i]) {                      // secours sans image
        ecrireCentre("Temps écoulé !", 640.f, 150.f, 48, OR);
        const char* noms[3] = {"Réessayer", "Recommencer le stage", "Retour au menu"};
        for (int k = 0; k < 3; ++k)
            Bouton(d.boutons[k].position, d.boutons[k].size, noms[k]).dessiner(fenetre_, police_);
    }
}

// Ecran de victoire : stage termine (stages 1 et 2) ou fin de l'aventure (dernier stage)
void Interface::dessinerVictoire() {
    const int i = std::min(stageVictoire_, 2);
    const PageVictoire& v = VICTOIRES[i];
    dessinerFond(fondVictoire_[i], victoireCharge_[i], 255);

    int score = 0, bonus = 0;
    float temps = 0.f;
    if (i == 2) {                                  // fin de l'aventure : total des 3 stages
        for (int k = 0; k <= 2; ++k) {
            score += jeu_.resultat(k).score;
            bonus += jeu_.resultat(k).bonus;
            temps += jeu_.resultat(k).temps;
        }
    } else {
        const Resultat& r = jeu_.resultat(stageVictoire_);
        score = r.score; bonus = r.bonus; temps = r.temps;
    }
    const std::string valeurs[3] = {std::to_string(score), horloge(temps), "+" + std::to_string(bonus)};
    for (int k = 0; k < 3; ++k)
        ecrire(valeurs[k], {v.x, v.lignes[k] - v.taille * 0.7f}, v.taille, OR);

    const sf::Vector2f pos = souris();
    for (const auto& b : v.boutons) eclairerZone(b, pos);
    if (!victoireCharge_[i]) {                     // secours sans image
        const char* noms[3] = {"Retour au menu", i == 2 ? "Rejouer l'aventure" : "Rejouer ce stage",
                               i == 2 ? "Quitter le jeu" : "Continuer"};
        for (int k = 0; k < 3; ++k)
            Bouton(v.boutons[k].position, v.boutons[k].size, noms[k]).dessiner(fenetre_, police_);
    }
}

void Interface::dessinerIndices() {
    const Page& pg = page(jeu_.stageCourant());
    const MotMystere& m = jeu_.stage().mots().at(jeu_.motSelectionne());
    for (int k = 0; k < 3; ++k) {
        const sf::FloatRect& carte = pg.cartes[k];
        if (k > 0 && k < m.indicesAffiches()) {
            // indice revele : la carte s'eclaire comme la premiere (lumiere ajoutee + liseré dore)
            sf::RectangleShape lumiere({carte.size.x - 18.f, carte.size.y - 14.f});
            lumiere.setPosition({carte.position.x + 9.f, carte.position.y + 7.f});
            lumiere.setFillColor(pg.eclairage);
            sf::RenderStates ajout;
            ajout.blendMode = sf::BlendAdd;
            fenetre_.draw(lumiere, ajout);
            sf::RectangleShape lisere({carte.size.x - 8.f, carte.size.y - 6.f});
            lisere.setPosition({carte.position.x + 4.f, carte.position.y + 3.f});
            lisere.setFillColor(sf::Color::Transparent);
            lisere.setOutlineThickness(3.f);
            lisere.setOutlineColor(sf::Color(255, 205, 90, 220));
            fenetre_.draw(lisere);
        }
        ecrireCentre(std::to_string(k + 1), pg.cercles[k].x, pg.cercles[k].y - 17.f, 26, sf::Color(255, 240, 200));

        std::string texte;
        sf::Color couleur = BRUN;
        if (k >= m.nombreIndices()) { texte = "Pas d'indice supplémentaire"; couleur = sf::Color(140, 110, 75); }
        else if (k < m.indicesAffiches()) texte = m.indice(k);
        else if (k == m.indicesAffiches() && !m.trouve()) { texte = "Clique pour révéler l'indice"; couleur = sf::Color(130, 95, 55); }
        else { texte = "Indice verrouillé"; couleur = sf::Color(150, 120, 85); }

        const auto lignes = couper(texte, carte.size.x - 100.f, 21);
        const float hauteur = 26.f * static_cast<float>(lignes.size());
        float y = carte.position.y + (carte.size.y - hauteur) / 2.f;
        for (const auto& l : lignes) { ecrire(l, {carte.position.x + 62.f, y}, 21, couleur); y += 26.f; }
    }
}

// Cadre sombre derriere la grille, pour que les cases ressortent bien
void Interface::dessinerPanneaux() {
    const Page& pg = page(jeu_.stageCourant());
    sf::RectangleShape voile(pg.grille.size);
    voile.setPosition(pg.grille.position);
    voile.setFillColor(sf::Color(8, 22, 56, 185));
    fenetre_.draw(voile);
}

void Interface::dessinerPartie() {
    const Page& pg = page(jeu_.stageCourant());
    Stage& stage = jeu_.stage();
    const sf::Vector2f pos = souris();
    const Etat etat = jeu_.etat();
    if (etat == Etat::Pause) { dessinerPause(); return; }       // la grille est cachee pendant la pause
    const int img = numeroImage(jeu_.stageCourant());
    dessinerFond(fondStage_[img], stageCharge_[img], 255);
    calculerGeometrie();
    dessinerPanneaux();

    // Score, temps, ampoules, meilleur score
    const int s = static_cast<int>(std::ceil(jeu_.tempsRestant()));
    char temps[16];
    std::snprintf(temps, sizeof temps, "00:%02d:%02d", s / 60, s % 60);
    ecrireCentre("Score : " + std::to_string(jeu_.score()), centre(pg.score).x, centre(pg.score).y - 15.f, 23, sf::Color(255, 244, 214));
    ecrireCentre(temps, centre(pg.temps).x, centre(pg.temps).y - 17.f, 26, sf::Color(255, 244, 214));
    ecrireCentre("x " + std::to_string(jeu_.ampoules()), centre(pg.ampoules).x, centre(pg.ampoules).y - 18.f, 28, sf::Color(255, 244, 214));
    if (pg.bonus) {          // stage 2 : "Bonus de rapidite" (bonus de fin de stage)
        const int pts = stage.bonusPoints();
        const bool encore = jeu_.bonusRapiditeObtenu();
        ecrireCentre(encore ? "+" + std::to_string(pts) + " pts" : "perdu",
                     centre(pg.valeur).x + 18.f, centre(pg.valeur).y - 18.f, 28,
                     encore ? sf::Color(40, 120, 30) : sf::Color(130, 110, 90));
    } else {
        ecrireCentre(std::to_string(jeu_.joueur().meilleurScore(jeu_.stageCourant())),
                     centre(pg.valeur).x, centre(pg.valeur).y - 18.f, 28, BRUN);
    }
    if (pg.progression) {    // barre de progression
        sf::RectangleShape piste(pg.piste.size);
        piste.setPosition(pg.piste.position);
        piste.setFillColor(sf::Color(10, 20, 44));
        piste.setOutlineThickness(1.5f);
        piste.setOutlineColor(sf::Color(120, 90, 40));
        fenetre_.draw(piste);
        const float part = static_cast<float>(stage.nombreTrouves()) / static_cast<float>(stage.nombreMots());
        if (part > 0.f) {
            sf::RectangleShape rempli({pg.piste.size.x * part, pg.piste.size.y});
            rempli.setPosition(pg.piste.position);
            rempli.setFillColor(sf::Color(80, 190, 50));
            fenetre_.draw(rempli);
        }
        ecrireCentre(std::to_string(stage.nombreTrouves()) + " / " + std::to_string(stage.nombreMots()) + " mots trouvés",
                     centre(pg.texteProgression).x, centre(pg.texteProgression).y - 12.f, 19, sf::Color(255, 244, 214));
    }

    dessinerIndices();
    dessinerGrille();

    // Ampoule : assombrie quand elle n'est pas utilisable
    if (!jeu_.ampouleDisponible()) {
        sf::RectangleShape gris(pg.utiliser.size);
        gris.setPosition(pg.utiliser.position);
        gris.setFillColor(sf::Color(0, 0, 0, 120));
        fenetre_.draw(gris);
    }
    // Bouton Effacer (n'existe pas dans l'image)
    sf::RectangleShape effacer(pg.effacer.size);
    effacer.setPosition(pg.effacer.position);
    effacer.setFillColor(sf::Color(14, 32, 72));
    effacer.setOutlineThickness(2.f);
    effacer.setOutlineColor(sf::Color(214, 160, 60));
    fenetre_.draw(effacer);
    ecrireCentre("Effacer", centre(pg.effacer).x, centre(pg.effacer).y - 11.f, 17, sf::Color(255, 244, 214));

    // Survol
    for (const auto* zone : {&pg.pause, &pg.utiliser, &pg.quitter, &pg.valider, &pg.effacer}) eclairerZone(*zone, pos);
    for (const auto& carte : pg.cartes) eclairerZone(carte, pos);
    for (int i = 0; i < 26; ++i) eclairerZone(pg.touches[i], pos);

    // Fin provisoire (les ecrans Victoire / Defaite viendront ensuite)
    if (etat == Etat::Victoire || etat == Etat::TempsEcoule) {
        sf::RectangleShape voile({1280.f, 720.f});
        voile.setFillColor(sf::Color(0, 0, 0, 170));
        fenetre_.draw(voile);
        ecrireCentre(etat == Etat::Victoire ? "Victoire !" : "Temps écoulé", 640.f, 260.f, 56, OR);
        ecrireCentre("Score : " + std::to_string(jeu_.score()), 640.f, 350.f, 30, sf::Color::White);
        if (etat == Etat::Victoire && jeu_.bonusGagne())
            ecrireCentre("Bonus de rapidité : +" + std::to_string(stage.bonusPoints()), 640.f, 395.f, 22, OR);
        ecrireCentre("Clique pour continuer", 640.f, 440.f, 22, sf::Color::White);
    }
}

void Interface::dessinerGrille() {
    Stage& stage = jeu_.stage();
    const MotMystere& choisi = stage.mots().at(jeu_.motSelectionne());
    const float cote = pasGrille_ - 4.f;

    for (const auto& [cle, c] : stage.grille().cases()) {
        const Position p{cle.first, cle.second};
        int indiceDansMot = -1;                       // place de la case dans le mot choisi
        for (int i = 0; i < choisi.longueur(); ++i) {
            const Position q = choisi.position(i);
            if (q.ligne == p.ligne && q.colonne == p.colonne) indiceDansMot = i;
        }
        const bool surligne = indiceDansMot >= 0;
        sf::RectangleShape carre({cote, cote});
        carre.setPosition(coin(p) + sf::Vector2f{2.f, 2.f});
        carre.setFillColor(surligne ? sf::Color(255, 232, 160) : sf::Color(240, 226, 190));
        carre.setOutlineThickness(surligne ? -3.f : -2.f);
        carre.setOutlineColor(surligne ? sf::Color(214, 130, 20) : sf::Color(150, 115, 60));
        fenetre_.draw(carre);

        const unsigned taille = static_cast<unsigned>(cote * 0.55f);
        const sf::Vector2f milieu = coin(p) + sf::Vector2f{pasGrille_ / 2.f, pasGrille_ / 2.f};
        if (surligne && indiceDansMot < static_cast<int>(saisie_.size()) && !choisi.trouve())
            ecrireCentre(std::string(1, saisie_[indiceDansMot]), milieu.x, milieu.y - taille * 0.7f, taille,
                         sf::Color(30, 70, 150));            // lettre tapee (pas encore validee)
        else if (c.visible())
            ecrireCentre(std::string(1, c.lettre()), milieu.x, milieu.y - taille * 0.7f, taille, BRUN);
    }

    // Numeros : mot horizontal = pastille a gauche, mot vertical = pastille a droite
    for (const auto& m : stage.mots()) {
        const bool h = m.direction() == Direction::Horizontal;
        const sf::Vector2f o = coin(m.depart());
        const sf::Vector2f c = o + sf::Vector2f{h ? 11.f : pasGrille_ - 11.f, 11.f};
        sf::CircleShape disque(8.5f);
        disque.setOrigin({8.5f, 8.5f});
        disque.setPosition(c);
        disque.setFillColor(h ? sf::Color(28, 70, 130) : sf::Color(190, 70, 40));
        fenetre_.draw(disque);
        ecrireCentre(std::to_string(m.numero()), c.x, c.y - 8.f, 13, sf::Color::White);
    }
}
