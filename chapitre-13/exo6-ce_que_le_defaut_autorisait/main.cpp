#include <iostream>
#include <string>

using namespace std;

int main() {
    string mot;
    long long W, H;
    cin >> mot >> W >> H;

    long long cx, cy, z;
    cin >> mot >> cx >> cy;
    cin >> mot >> z;

    int n;
    cin >> n;

    auto P = [&](long long x, long long y) {
        return std::pair<long long, long long>(
            (x - cx) * z + W / 2, (y - cy) * z + H / 2);
    };

    int repares = 0, casses = 0, intacts = 0;
    for (int i = 0; i < n; ++i) {
        string nom, genre;
        long long x, y;
        cin >> nom >> genre >> x >> y;

        long long donx, dony;   // ce qu'on donne au moteur
        long long vuX, vuY;     // pixel voulu
        if (genre == "MONDE") {
            donx = x; dony = y;
            auto p = P(x, y); vuX = p.first; vuY = p.second;
        } else if (genre == "MAIN") {
            auto p = P(x, y); donx = p.first; dony = p.second;
            vuX = donx; vuY = dony;
        } else { // ECRAN
            donx = x; dony = y; vuX = x; vuY = y;
        }

        // avant : le moteur ignore la camera
        long long ax = donx, ay = dony;
        // apres : le moteur applique P
        auto q = P(donx, dony);
        long long bx = q.first, by = q.second;

        bool justeAvant = (ax == vuX && ay == vuY);
        bool justeApres = (bx == vuX && by == vuY);
        string statut;
        if (justeAvant && justeApres) { statut = "INTACT"; ++intacts; }
        else if (!justeAvant && justeApres) { statut = "REPARE"; ++repares; }
        else { statut = "CASSE"; ++casses; }

        cout << nom << " AVANT " << ax << " " << ay << " APRES " << bx << " " << by
             << " " << statut << "\n";
    }

    cout << "REPARES " << repares << "\n";
    cout << "CASSES " << casses << "\n";
    cout << "INTACTS " << intacts << "\n";
    return 0;
}
