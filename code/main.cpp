#include "filesystem.h"
#include "memoire.h"
#include <iostream>
#include "processus.h"
#include "scheduler.h"

using namespace std;

int main() {
    int choix = -1;

    do {
        cout << "\n============================\n";
        cout << "    ESINOS - MINI NOYAU\n";
        cout << "============================\n";
        cout << "1. Gestion des processus\n";
        cout << "2. Ordonnancement\n";
        cout << "3. Gestion de la memoire\n";
        cout << "4. Systeme de fichiers\n";
        cout << "0. Quitter\n";
        cout << "Votre choix : ";

        if (!(cin >> choix))
            return 1;

        switch (choix) {
            case 1:
                menuProcessus();
                break;

            case 2:
                menuScheduler();
                break;

            case 3:
                 menuMemoire();
                break;
            case 4:
                menuFilesystem();
                break;

            case 0:
                cout << "Au revoir !\n";
                break;

            default:
               cout << "Choix invalide !\n";
        }

    } while (choix != 0);

    return 0;
}
