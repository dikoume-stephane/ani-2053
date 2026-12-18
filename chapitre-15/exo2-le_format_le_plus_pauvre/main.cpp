#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string mot;
    long long binaires = 0, textes = 0, sommets = 0;

    while (cin >> mot) {
        if (mot == "FICHIER") {
            string nom;
            unsigned long long taille, n;
            cin >> nom >> taille >> n;
            if (taille >= 84 && taille == 84 + 50ULL * n) {
                cout << nom << " BINAIRE " << n << " TRIANGLES " << 3ULL * n
                     << " SOMMETS\n";
                ++binaires;
                sommets += 3ULL * n;
            } else {
                cout << nom << " TEXTE\n";
                ++textes;
            }
        } else if (mot == "EXPORT") {
            string nom;
            unsigned long long t;
            cin >> nom >> t;
            cout << nom << " TAILLE " << 84ULL + 50ULL * t << "\n";
        } else if (mot == "SOURCE") {
            vector<string> garde, perdu;
            string line;
            getline(cin, line);
            size_t pos = 0;
            while (true) {
                while (pos < line.size() && line[pos] == ' ') ++pos;
                if (pos >= line.size()) break;
                size_t fin = pos;
                while (fin < line.size() && line[fin] != ' ') ++fin;
                string p = line.substr(pos, fin - pos);
                if (p == "POSITION" || p == "NORMALE")
                    garde.push_back(p);
                else
                    perdu.push_back(p);
                pos = fin;
            }
            cout << "GARDE";
            if (garde.empty()) cout << " AUCUNE";
            else for (const string &x : garde) cout << " " << x;
            cout << "\n";
            cout << "PERDU";
            if (perdu.empty()) cout << " AUCUNE";
            else for (const string &x : perdu) cout << " " << x;
            cout << "\n";
        }
    }

    cout << "BINAIRES " << binaires << "\n";
    cout << "TEXTES " << textes << "\n";
    cout << "SOMMETS " << sommets << "\n";
    return 0;
}
