#include "scheduler.h"
#include "processus.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Simulation des processus
void executer(vector<Processus> processus) {
    int temps = 0;
    int attente = 0;
    int nombre = 0;

    for (const auto& p : processus) {
        if (p.duree <= 0)
            continue;

        cout << "Processus : " << p.nom
             << " | Debut : " << temps;

        attente += temps;
        temps += p.duree;
        nombre++;

        cout << " | Fin : " << temps << endl;
    }

    if (nombre == 0) {
        cout << "Aucun processus valide.\n";
        return;
    }

    cout << "Temps total : " << temps << endl;
    cout << "Temps moyen d'attente : "
         << (double)attente / nombre << endl;
}

// Algorithme FCFS
void fcfs() {
    cout << "\n--- FCFS ---\n";
    executer(liste);
}

// Algorithme SJF
void sjf() {
    vector<Processus> copie = liste;

    stable_sort(copie.begin(), copie.end(),
        [](const Processus& a, const Processus& b) {
            return a.duree < b.duree;
        });

    cout << "\n--- SJF ---\n";
    executer(copie);
}

// Menu ordonnancement
void roundRobin() {
    int quantum;

    cout << "Donner le quantum : ";
    cin >> quantum;

    if (quantum <= 0) {
        cout << "Quantum invalide.\n";
        return;
    }

    vector<Processus> copie = liste;
    int temps = 0;
    int attente = 0;
    int nombre = 0;
    bool actif;

    cout << "\n--- ROUND ROBIN ---\n";

    do {
        actif = false;

        for (auto& p : copie) {
            if (p.duree > 0) {
                actif = true;

                int execution = min(quantum, p.duree);

                cout << p.nom
                     << " | Debut : " << temps;

                temps += execution;
                p.duree -= execution;

                cout << " | Fin : " << temps << endl;

                if (p.duree == 0) {
                    nombre++;
                }
            }
        }
    } while (actif);

    cout << "Temps total : " << temps << endl;
}
void menuScheduler() {
    int choix;

    do {
        cout << "\n--- ORDONNANCEMENT ---\n";
        cout << "1. FCFS\n";
        cout << "2. SJF\n";
        cout << "3. Round Robin\n";
        cout << "0. Retour\n";
        cout << "Votre choix : ";

        if (!(cin >> choix))
            return;

        switch (choix) {
            case 1:
                fcfs();
                break;
            case 2:
                sjf();
                break;
           case 3:
                roundRobin();
                break;
            case 0:
                break;
            default:
                cout << "Choix invalide.\n";
        }

    } while (choix != 0);
}
