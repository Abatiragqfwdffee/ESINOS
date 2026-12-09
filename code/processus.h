#ifndef PROCESSUS_H
#define PROCESSUS_H

#include <string>
#include <vector>

struct Processus {
    int pid;
    std::string nom;
    std::string etat;
    int duree;
};

extern std::vector<Processus> liste;

void creerProcessus();
void afficherProcessus();
void supprimerProcessus();
void menuProcessus();

#endif
