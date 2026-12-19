#include <iostream>
#include <string>

using namespace std;

int main()
{
    string mot, mode;
    cin >> mot;
    if (!(cin >> mode)) return 0;
    bool corrige = (mode == "AVEC_CORRECTION");

    int n;
    cin >> n;

    int echecs = 0, aveugles = 0;
    for (int i = 0; i < n; ++i)
    {
        string nom;
        long long x, y, w, h;
        int fx, fy;
        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        // Ce que le temoin attend
        long long u0 = x, v0 = y, u1 = x + w, v1 = y + h;
        if (fx)
        {
            u0 = x + w;
            u1 = x;
        }
        if (fy)
        {
            v0 = y + h;
            v1 = y;
        }

        // Ce que le moteur donne
        long long mu0 = x, mv0 = y, mu1 = x + w, mv1 = y + h;
        if (corrige)
        {
            mu0 = u0;
            mv0 = v0;
            mu1 = u1;
            mv1 = v1;
        }

        string verdict;
        if (!fx && !fy)
        {
            verdict = "AVEUGLE";
            ++aveugles;
        }
        else if (mu0 == u0 && mv0 == v0 && mu1 == u1 && mv1 == v1)
        {
            verdict = "OK";
        }
        else
        {
            verdict = "ECHEC";
            ++echecs;
        }
        cout << nom << " " << mu0 << " " << mv0 << " " << mu1 << " " << mv1
             << " " << verdict << "\n";
    }

    cout << "ECHECS " << echecs << "\n";
    cout << "AVEUGLES " << aveugles << "\n";
    cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << "\n";
    return 0;
}
