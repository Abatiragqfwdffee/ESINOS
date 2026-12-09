#include <iostream>
#include <limits>
#include "memoire.h"
#include "memoire_avancee.h"
using namespace std;

const int TOTAL = 1024;
int utilisee = 0;

void menuMemoire() {
    int choix, taille;

    do {
        cout << "\n--- GESTION DE LA MEMOIRE ---\n";
        cout << "1. Allouer de la memoire\n";
        cout << "2. Liberer de la memoire\n";
        cout << "3. Afficher la memoire\n";
        cout << "4. Pagination\n";
        cout << "5. TLB\n";
        cout << "6. LRU\n";
        cout << "7. EAT\n";
        cout << "0. Retour\n";
        cout << "Votre choix : ";

        if (!(cin >> choix)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choix) {
            case 1:
                cout << "Taille en Mo : ";
                if (!(cin >> taille)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                if (taille > 0 && taille <= TOTAL - utilisee) {
                    utilisee += taille;
                    cout << "Allocation reussie !\n";
                } else {
                    cout << "Allocation impossible !\n";
                }
                break;

            case 2:
                cout << "Taille a liberer : ";
                if (!(cin >> taille)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }

                if (taille > 0 && taille <= utilisee) {
                    utilisee -= taille;
                    cout << "Memoire liberee !\n";
                } else {
                    cout << "Taille invalide !\n";
                }
                break;

            case 3:
                cout << "Memoire totale : " << TOTAL << " Mo\n";
                cout << "Memoire utilisee : " << utilisee << " Mo\n";
                cout << "Memoire libre : " << TOTAL - utilisee << " Mo\n";
                break;
            case 4:
                
                pagination();
                break;

            case 5:
                tlb();
                break;

            case 6:
               lru();
               break;

            case 7:
               eat();
               break;
            case 0:
                return;

            default:
                cout << "Choix invalide !\n";
        }
    } while (true);
}
