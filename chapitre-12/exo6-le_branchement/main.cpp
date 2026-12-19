#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Evenement
{
    long long s;
    string quoi;
};

int main()
{
    string mot, mode, mot2, doc;
    cin >> mot >> mode;
    long long I;
    cin >> mot >> I;
    cin >> mot2 >> doc;

    vector<Evenement> ev;
    Evenement e;
    while (cin >> e.s >> e.quoi)
    {
        ev.push_back(e);
        if (e.quoi == "FIN")
            break;
    }

    bool naif = (mode == "NAIF");
    string chemin = doc;
    long long changementsDoc = 0;
    long long changements = 0;
    bool etoile = false;
    long long E = 0;
    bool change = false;
    bool fini = false;
    long long finS = 0;
    size_t idx = 0;

    for (long long s = 0; !fini; ++s)
    {
        while (idx < ev.size() && ev[idx].s == s)
        {
            const string &q = ev[idx].quoi;
            if (q == "FIN")
            {
                fini = true;
                finS = s;
                break;
            }
            if (q == "CHANGE")
            {
                ++changements;
                change = true;
                etoile = true;
            }
            else if (q == "CTRL_S")
            {
                cout << s << " MANUEL " << chemin << " " << changements << "\n";
                etoile = false;
                change = false;
                E = 0;
                if (chemin == doc)
                    changementsDoc = changements;
            }
            ++idx;
        }
        if (fini)
            break;
        if (s >= 1)
        {
            E += 1;
            if (change && E >= I)
            {
                string cheminSecours = chemin + ".auto";
                cout << s << " AUTO " << cheminSecours << " " << changements << "\n";
                change = false;
                E = 0;
                if (naif)
                {
                    chemin = cheminSecours;
                    etoile = false;
                }
            }
        }
    }

    cout << "FIN " << finS << "\n";
    cout << "CHEMIN_COURANT " << chemin << "\n";
    cout << "ETOILE " << (etoile ? "OUI" : "NON") << "\n";
    cout << "DOCUMENT " << changementsDoc << " SUR " << changements << "\n";
    cout << "HORS_DOCUMENT " << (changements - changementsDoc) << "\n";
    return 0;
}
