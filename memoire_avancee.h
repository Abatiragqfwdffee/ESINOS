#ifndef MEMOIRE_AVANCEE_H
#define MEMOIRE_AVANCEE_H
#include <limits>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 1. Pagination
inline void pagination() {
    int adresse;
    const int taillePage = 256;
    int table[] = {2, 0, 3, 1};

    cout << "Adresse virtuelle : ";
    cin >> adresse;

    if (adresse < 0 || adresse >= 1024) {
        cout << "Adresse invalide\n";
        return;
    }

    int page = adresse / taillePage;
    int offset = adresse % taillePage;
    int cadre = table[page];

    cout << "Page : " << page << endl;
    cout << "Offset : " << offset << endl;
    cout << "Cadre : " << cadre << endl;
    cout << "Adresse physique : "
         << cadre * taillePage + offset << endl;
}

// 2. TLB
inline void tlb() {
    vector<int> cache;
    int page;

    while (true) {
        cout << "Numero de page (-1 pour quitter) : ";
        if (!(cin >> page)) {
    if (cin.eof()) return;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Saisie invalide !\n";
    continue;
}
        if (page == -1) break;

        if (page < 0 || page > 3) {
            cout << "Page invalide\n";
            continue;
        }

        auto it = find(cache.begin(), cache.end(), page);

        if (it != cache.end()) {
            cout << "TLB HIT\n";
            cache.erase(it);
        } else {
            cout << "TLB MISS\n";

            if (cache.size() == 2)
                cache.erase(cache.begin());
        }

        cache.push_back(page);

        int table[] = {2, 0, 3, 1};
        cout << "Cadre : " << table[page] << endl;
    }
}

// 3. LRU
inline void lru() {
    vector<int> cadres;
    int page;
    int defauts = 0;

    while (true) {
        cout << "Page (-1 pour quitter) : ";
        cin >> page;

        if (page == -1) break;
        if (page < 0) continue;

        auto it = find(cadres.begin(), cadres.end(), page);

        if (it != cadres.end()) {
            cout << "Page HIT\n";
            cadres.erase(it);
        } else {
            defauts++;
            cout << "Defaut de page\n";

            if (cadres.size() == 3) {
                cout << "Page remplacee : "
                     << cadres.front() << endl;
                cadres.erase(cadres.begin());
            }
        }

        cadres.push_back(page);

        cout << "Cadres : ";
        for (int p : cadres)
            cout << p << " ";

        cout << endl;
    }

    cout << "Nombre de defauts : "
         << defauts << endl;
}

// 4. EAT
inline void eat() {
    double h, t, m;

    cout << "Taux de HIT (%) : ";
    cin >> h;

    cout << "Temps TLB (ns) : ";
    cin >> t;

    cout << "Temps RAM (ns) : ";
    cin >> m;

    if (h < 0 || h > 100 || t < 0 || m < 0) {
        cout << "Valeurs invalides\n";
        return;
    }

    h = h / 100.0;

    double resultat =
        h * (t + m) +
        (1 - h) * (t + 2 * m);

    cout << "EAT = " << resultat << " ns\n";
}

#endif

