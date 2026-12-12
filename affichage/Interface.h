#pragma once
#include "Audio.h"
#include "Bouton.h"
#include "Jeu.h"
#include "Reglages.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

// Les ecrans du jeu, dans l'ordre ou le joueur les rencontre
enum class Ecran { Accueil, Menu, Parametres, Selection, Partie, Victoire, Defaite, Aide, ConfirmerQuitter };

// Fenetre SFML : lit les clics et le clavier, puis dessine.
class Interface {
public:
    explicit Interface(Jeu& jeu);
    bool initialiser();
    void executer();
private:
    // fenetre
    void creerFenetre(bool pleinEcran);
    void ajusterVue();
    sf::Vector2f souris() const;

    // evenements
    void gererEvenements();
    void gererClic(sf::Vector2f p);
    void gererClicMenu(sf::Vector2f p);
    void gererClicParametres(sf::Vector2f p);
    void gererClicSelection(sf::Vector2f p);
    void gererClicPartie(sf::Vector2f p);
    void gererClicVictoire(sf::Vector2f p);
    void gererClicDefaite(sf::Vector2f p);
    void choisirMot(int index);
    void motSuivant();
    void entrerPartie(int index);
    void ajouterLettre(char lettre);
    void gererSaisie(char32_t caractere);
    void valider();
    void continuerPartie();
    void lancerStage(int index);
    bool aProgression();
    void annoncer(const std::string& texte);
    void ouvrirParametres();
    void majAudio();
    void appliquerReglages();
    void mettreAJourGlisseur();

    // dessin
    void dessiner();
    void dessinerFond(const sf::Texture& image, bool chargee, unsigned opacite);
    void dessinerAccueil();
    void dessinerMenu();
    void dessinerParametres();
    void dessinerInterrupteur(float centreY, bool actif);
    void dessinerGlisseur(float centreY, int valeur, bool actif);
    void dessinerSelection();
    void dessinerAnnonce();
    void dessinerPartie();
    void dessinerAide();
    void dessinerPause();
    void dessinerConfirmation();
    void dessinerDefaite();
    void dessinerVictoire();
    void dessinerIndices();
    void dessinerGrille();
    void dessinerPanneaux();
    void eclairer(const Bouton& bouton, sf::Vector2f souris, bool actif);
    void eclairerZone(const sf::FloatRect& zone, sf::Vector2f souris);
    void calculerGeometrie();
    std::vector<std::string> couper(const std::string& texte, float largeur, unsigned taille);
    void ecrire(const std::string& texte, sf::Vector2f p, unsigned taille = 20,
                sf::Color couleur = sf::Color(30, 30, 40));
    void ecrireCentre(const std::string& texte, float centreX, float y, unsigned taille,
                      sf::Color couleur);
    sf::Vector2f coin(Position p) const;

    Jeu& jeu_;
    sf::RenderWindow fenetre_;
    sf::Font police_;
    sf::Texture fondAccueil_;                 // image avec le bouton START
    sf::Texture fondMenu_;                    // image du menu des mots croises
    sf::Texture fondParametres_;              // image des parametres (sans les commandes)
    sf::Texture fondSelection_;               // image de la selection des stages
    sf::Texture fondStage_[3];                // images de l'ecran de jeu (stages 1, 2 et 3)
    sf::Texture fondAide_;                    // image "Comment jouer ?"
    bool aideCharge_ = false;
    sf::Texture fondConfirmation_;            // image "Etes-vous sur de quitter ?"
    bool confirmationChargee_ = false;
    sf::Texture fondPause_;                   // image "Jeu en pause"
    bool pauseCharge_ = false;
    sf::Texture fondDefaite_[3];              // images de defaite (un par stage)
    sf::Texture fondVictoire_[3];             // images de victoire (stage 1, stage 2, fin de l'aventure)
    sf::Texture carteOuverte_[2];             // cartes 2 et 3 sans cadenas (debloquees)
    bool accueilCharge_ = false;
    bool menuCharge_ = false;
    bool parametresCharge_ = false;
    bool selectionCharge_ = false;
    bool stageCharge_[3] = {false, false, false};
    bool victoireCharge_[3] = {false, false, false};
    bool defaiteCharge_[3] = {false, false, false};
    int stageDefaite_ = 0;                    // stage perdu et ce qu'il avait rapporte
    int scoreDefaite_ = 0;
    int trouvesDefaite_ = 0;
    int totalDefaite_ = 0;
    int stageVictoire_ = 0;                   // stage qui vient d'etre gagne
    bool carteChargee_[2] = {false, false};
    Ecran ecran_ = Ecran::Accueil;
    std::string saisie_;
    std::string message_;
    std::string annonce_;                     // petit message affiche en bas de l'ecran
    float annonceTemps_ = 0.f;

    Audio audio_;                             // musique et effets sonores
    Ecran ecranAudio_ = Ecran::Accueil;       // ecran precedent, pour declencher les jingles
    Reglages reglages_;                       // reglages en vigueur
    Reglages brouillon_;                      // reglages en cours de modification
    sf::Vector2f origineGrille_{0.f, 0.f};    // place de la grille dans la fenetre
    float pasGrille_ = 50.f;                  // cote d'une case + espace
    int glisseur_ = -1;                       // 0 = volume musique, 1 = volume effets, -1 = aucun

    // Zones cliquables posees sur les boutons des images (fenetre 1280x720).
    // Les boutons sont dessines dans l'image : le code ne fait que les detecter.
    Bouton demarrer_{{452.f, 580.f}, {376.f, 96.f}, "START"};
    Bouton jouer_{{818.f, 292.f}, {370.f, 70.f}, "Jouer"};
    Bouton continuer_{{819.f, 370.f}, {362.f, 67.f}, "Continuer"};
    Bouton commentJouer_{{819.f, 442.f}, {362.f, 66.f}, "Comment jouer"};
    Bouton parametres_{{819.f, 514.f}, {362.f, 66.f}, "Parametres"};
    Bouton quitter_{{819.f, 586.f}, {362.f, 64.f}, "Quitter"};

    // Ecran Parametres
    Bouton reinitialiser_{{296.f, 598.f}, {248.f, 66.f}, "Réinitialiser"};
    Bouton appliquer_{{564.f, 598.f}, {264.f, 66.f}, "Appliquer"};
    Bouton retourParametres_{{848.f, 598.f}, {288.f, 66.f}, "Retour au menu"};

    // Ecran Selection
    Bouton retourSelection_{{24.f, 648.f}, {296.f, 60.f}, "Retour au menu"};

};
