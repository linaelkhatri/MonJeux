// Test de la logique, sans SFML
#include "Jeu.h"
#include "Reglages.h"
#include <cstdio>
#include <iostream>

int erreurs = 0;
#define VERIFIER(c) do { if (!(c)) { std::cout << "ECHEC ligne " << __LINE__ << '\n'; ++erreurs; } } while (0)

int main() {
    Jeu jeu;
    VERIFIER(jeu.demarrerStage(0));
    VERIFIER(!jeu.demarrerStage(1));
    VERIFIER(!jeu.proposer("faux") && jeu.score() == 0);
    VERIFIER(!jeu.utiliserAmpoule() && !jeu.ampouleDisponible());   // avant les 3 indices
    for (int i = 0; i < 3; ++i) VERIFIER(jeu.demanderIndice());
    VERIFIER(!jeu.demanderIndice());
    VERIFIER(jeu.utiliserAmpoule() && jeu.score() == 0 && jeu.ampoules() == 2);
    VERIFIER(jeu.proposer("hotel") && jeu.score() == 100);   // pas de bonus +10
    VERIFIER(!jeu.proposer("hotel") && jeu.score() == 100);  // une seule fois
    jeu.basculerPause(); jeu.mettreAJour(100.f);
    VERIFIER(jeu.tempsRestant() == 240.f);
    jeu.basculerPause();
    const char* reste[] = {"BILLET", "SAHARA", "BAGAGE", "PARIS", "BATEAU"};
    for (int i = 0; i < 5; ++i) { jeu.selectionner(i + 1); VERIFIER(jeu.proposer(reste[i])); }
    VERIFIER(jeu.etat() == Etat::Victoire && jeu.score() == 720);
    VERIFIER(jeu.joueur().stagesDebloques() == 2);

    VERIFIER(jeu.demarrerStage(0));                    // sans ampoule : 730
    const char* tous[] = {"HOTEL", "BILLET", "SAHARA", "BAGAGE", "PARIS", "BATEAU"};
    for (int i = 0; i < 6; ++i) { jeu.selectionner(i); jeu.proposer(tous[i]); }
    VERIFIER(jeu.score() == 730 && jeu.joueur().meilleurScore(0) == 730);

    jeu.demarrerStage(0); jeu.mettreAJour(481.f);
    VERIFIER(jeu.etat() == Etat::TempsEcoule && !jeu.proposer("HOTEL"));

    VERIFIER(jeu.joueur().sauvegarder("test_sauvegarde.txt"));
    Joueur j;
    VERIFIER(j.charger("test_sauvegarde.txt") && j.meilleurScore(0) == 730 && j.stagesDebloques() == 2);
    std::remove("test_sauvegarde.txt");

    // BILLET a 3 indices : l'ampoule est possible apres le 3e
    jeu.demarrerStage(0); jeu.selectionner(1);
    VERIFIER(jeu.demanderIndice() && jeu.demanderIndice() && !jeu.ampouleDisponible());
    VERIFIER(jeu.demanderIndice() && !jeu.demanderIndice() && jeu.ampouleDisponible());
    VERIFIER(jeu.utiliserAmpoule() && jeu.ampoules() == 2);
    jeu.quitterStage();

    // Stage 2 : debloque apres la victoire du stage 1, 6 mots, 680 points sans ampoule
    jeu.demarrerStage(0);
    for (int i = 0; i < 6; ++i) { jeu.selectionner(i); jeu.proposer(tous[i]); }
    VERIFIER(jeu.etat() == Etat::Victoire && jeu.demarrerStage(1) && jeu.stage().nombreMots() == 6);
    const char* corps[] = {"CERVEAU", "ESTOMAC", "POUMON", "LANGUE", "MUSCLE", "COEUR"};
    for (int i = 0; i < 6; ++i) { jeu.selectionner(i); VERIFIER(jeu.proposer(corps[i])); }
    VERIFIER(jeu.etat() == Etat::Victoire && jeu.score() == 730 && jeu.bonusGagne()   // 680 + 50 (rapide)
             && jeu.joueur().stagesDebloques() == 3);
    VERIFIER(jeu.resultat(1).fait && jeu.resultat(1).bonus == 50 && jeu.resultat(1).temps == 0.f);
    jeu.demarrerStage(1); jeu.mettreAJour(121.f);                  // trop lent : pas de bonus
    for (int i = 0; i < 6; ++i) { jeu.selectionner(i); jeu.proposer(corps[i]); }
    VERIFIER(jeu.score() == 680 && !jeu.bonusGagne() && jeu.resultat(1).bonus == 0 && jeu.resultat(1).temps == 121.f);
    jeu.demarrerStage(1); jeu.selectionner(0);                     // une ampoule fait baisser le score
    for (int i = 0; i < 3; ++i) jeu.demanderIndice();
    VERIFIER(jeu.proposer("CERVEAU") && jeu.score() == 110);
    jeu.selectionner(1); for (int i = 0; i < 3; ++i) jeu.demanderIndice();
    VERIFIER(jeu.utiliserAmpoule() && jeu.score() == 80);
    jeu.quitterStage();

    // Stage 3 : debloque apres le stage 2
    VERIFIER(jeu.demarrerStage(2) && jeu.stage().nombreMots() == 6);
    const char* ia[] = {"ALGORITHME", "LANGAGE", "LOGICIEL", "PROGRAMME", "ROBOT", "RAISONNEMENT"};
    for (int i = 0; i < 6; ++i) { jeu.selectionner(i); VERIFIER(jeu.proposer(ia[i])); }
    VERIFIER(jeu.etat() == Etat::Victoire && jeu.score() == 730 && jeu.joueur().stagesDebloques() == 4);
    jeu.quitterStage();

    // Defaite : le temps (4 minutes) s'ecoule
    jeu.demarrerStage(0);
    jeu.selectionner(0); jeu.proposer("HOTEL");
    jeu.mettreAJour(239.f);
    VERIFIER(jeu.etat() == Etat::EnCours);
    jeu.mettreAJour(2.f);
    VERIFIER(jeu.etat() == Etat::TempsEcoule && jeu.stage().nombreTrouves() == 1 && jeu.score() == 110);
    jeu.quitterStage();

    Reglages r;
    r.musique = false; r.volumeMusique = 35; r.pleinEcran = true;
    VERIFIER(r.sauvegarder("test_reglages.txt"));
    Reglages r2;
    VERIFIER(r2.charger("test_reglages.txt") && !r2.musique && r2.effets
             && r2.volumeMusique == 35 && r2.volumeEffets == 80 && r2.pleinEcran);
    r2.reinitialiser();
    VERIFIER(r2.musique && r2.volumeMusique == 70 && !r2.pleinEcran);
    std::remove("test_reglages.txt");
    VERIFIER(!r2.charger("absent.txt") && r2.volumeMusique == 70);

    std::cout << (erreurs ? "Des tests ont echoue\n" : "Tous les tests sont reussis\n");
    return erreurs;
}
