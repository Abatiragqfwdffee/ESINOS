#include <iostream>
#include <map>
#include <string>
#include <limits>
#include "filesystem.h"

using namespace std;

static map<string, string> fichiers;

void menuFilesystem() {
    int choix;
    string nom, contenu;

    do {
        cout << "\n--- SYSTEME DE FICHIERS ---\n";
        cout << "1. Creer un fichier\n";
        cout << "2. Ecrire dans un fichier\n";
        cout << "3. Lire un fichier\n";
        cout << "4. Afficher les fichiers\n";
        cout << "5. Supprimer un fichier\n";
        cout << "0. Retour\n";
        cout << "Votre choix : ";

        if (!(cin >> choix)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choix) {
            case 1:
                cout << "Nom du fichier : ";
                cin >> nom;

                if (fichiers.count(nom))
                    cout << "Fichier deja existant !\n";
                else {
                    fichiers[nom] = "";
                    cout << "Fichier cree !\n";
                }
                break;

            case 2:
                cout << "Nom du fichier : ";
                cin >> nom;

                if (fichiers.count(nom)) {
                    cout << "Contenu : ";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    getline(cin, contenu);
                    fichiers[nom] = contenu;
                    cout << "Ecriture reussie !\n";
                } else {
                    cout << "Fichier introuvable !\n";
                }
                break;

            case 3:
                cout << "Nom du fichier : ";
                cin >> nom;

                if (fichiers.count(nom))
                    cout << fichiers[nom] << endl;
                else
                    cout << "Fichier introuvable !\n";
                break;

            case 4:
                if (fichiers.empty())
                    cout << "Aucun fichier.\n";

                for (const auto& f : fichiers)
                    cout << f.first << endl;
                break;

            case 5:
                cout << "Nom du fichier : ";
                cin >> nom;

                if (fichiers.erase(nom))
                    cout << "Fichier supprime !\n";
                else
                    cout << "Fichier introuvable !\n";
                break;

            case 0:
                return;

            default:
                cout << "Choix invalide !\n";
        }
    } while (true);
}
