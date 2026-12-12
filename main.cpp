#include "Interface.h"
#include <iostream>

int main() {
    Jeu jeu;
    Interface interface_(jeu);
    if (!interface_.initialiser()) {
        std::cerr << "Police introuvable.\n";
        return 1;
    }
    interface_.executer();
}
