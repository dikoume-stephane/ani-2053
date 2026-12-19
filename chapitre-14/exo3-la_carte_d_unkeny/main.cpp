#include <iostream>
#include <map>
#include <string>

using namespace std;

int main() {
    map<string, int> dossiers;
    int racine = 0, total = 0;

    string chemin;
    while (cin >> chemin) {
        ++total;
        size_t slash = chemin.find('/');
        if (slash == string::npos) ++racine;
        else ++dossiers[chemin.substr(0, slash)];
    }

    for (const auto &d : dossiers)
        cout << d.first << " " << d.second << "\n";

    cout << "RACINE " << racine << "\n";
    cout << "DOSSIERS " << dossiers.size() << "\n";
    cout << "FICHIERS " << total << "\n";

    string deborde = "AUCUN";
    if (dossiers.size() >= 2) {
        string meilleur;
        int maxi = 0;
        bool egalite = false;
        for (const auto &d : dossiers) {
            if (d.second > maxi) {
                maxi = d.second;
                meilleur = d.first;
                egalite = false;
            } else if (d.second == maxi) {
                egalite = true;
            }
        }
        if (!egalite && maxi >= 6) {
            bool troisFois = true;
            for (const auto &d : dossiers) {
                if (d.first == meilleur) continue;
                if (d.second * 3 > maxi) { troisFois = false; break; }
            }
            if (troisFois) deborde = meilleur;
        }
    }
    cout << "DEBORDE " << deborde << "\n";
    return 0;
}
