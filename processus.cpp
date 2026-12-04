#include "processus.h"
#include <iostream>
#include <vector>
using namespace std;

// Liste des processus
vector<Processus> liste;
int prochainPID = 1;

// Creation d'un processus
void creerProcessus() {
    Processus p;

    p.pid = prochainPID++;

    cout << "Nom du processus : ";
    cin >> p.nom;

    cout << "Duree d'execution : ";
    cin >> p.duree;

    p.etat = "Pret";

    liste.push_back(p);

    cout << "Processus cree avec succes !\n";
}

// Affichage des processus
void afficherProcessus() {
    if (liste.empty()) {
        cout << "Aucun processus.\n";
        return;
    }

    for (const auto& p : liste) {
        cout << "PID : " << p.pid
             << " | Nom : " << p.nom
             << " | Etat : " << p.etat
             << " | Duree : " << p.duree
             << endl;
    }
}

// Suppression d'un processus
void supprimerProcessus() {
    int pid;

    cout << "PID a supprimer : ";
    cin >> pid;

    for (auto it = liste.begin();
         it != liste.end(); ++it) {

        if (it->pid == pid) {
            liste.erase(it);
            cout << "Processus supprime !\n";
            return;
        }
    }

    cout << "Processus introuvable.\n";
}

// Menu de gestion des processus
void menuProcessus() {
    int choix;

    do {
        cout << "\n--- GESTION DES PROCESSUS ---\n";
        cout << "1. Creer un processus\n";
        cout << "2. Afficher les processus\n";
        cout << "3. Supprimer un processus\n";
        cout << "0. Retour\n";
        cout << "Votre choix : ";
        if (!(cin >> choix)) return;

        switch (choix) {
            case 1:
                creerProcessus();
                break;
            case 2:
                afficherProcessus();
                break;
            case 3:
                supprimerProcessus();
                break;
            case 0:
                break;
            default:
                cout << "Choix invalide.\n";
        }
    } while (choix != 0);
}
