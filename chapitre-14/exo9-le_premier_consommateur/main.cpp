#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main() {
    set<string> offres;
    vector<string> ordre;
    vector<int> compte;
    long long appels = 0;

    string mot;
    while (cin >> mot) {
        if (mot == "OFFRE") {
            string nom;
            cin >> nom;
            offres.insert(nom);
        } else {
            // deux formes : "lieu CALCULE nom" ou "lieu APPELLE nom"
            string action, nom;
            cin >> action >> nom;
            if (action == "APPELLE") {
                ++appels;
            } else if (action == "CALCULE") {
                bool vu = false;
                for (size_t i = 0; i < ordre.size(); ++i) {
                    if (ordre[i] == nom) { compte[i]++; vu = true; break; }
                }
                if (!vu) { ordre.push_back(nom); compte.push_back(1); }
            }
        }
    }

    int manques = 0, doublons = 0;
    string premier;
    int meilleur = -1;

    for (size_t i = 0; i < ordre.size(); ++i) {
        bool offre = offres.count(ordre[i]) > 0;
        if (offre) {
            ++doublons;
            cout << ordre[i] << " DOUBLON " << compte[i] << "\n";
        } else {
            ++manques;
            cout << ordre[i] << " MANQUE " << compte[i] << "\n";
            if (compte[i] > meilleur) { meilleur = compte[i]; premier = ordre[i]; }
        }
    }

    cout << "APPELS " << appels << "\n";
    cout << "MANQUES " << manques << "\n";
    cout << "DOUBLONS " << doublons << "\n";
    cout << "PREMIER_MANQUE " << (premier.empty() ? "AUCUN" : premier) << "\n";
    return 0;
}
