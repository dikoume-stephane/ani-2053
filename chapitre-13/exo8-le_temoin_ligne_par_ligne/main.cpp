#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string mot;
    int r;
    cin >> mot >> r;
    set<int> defaut;
    for (int i = 0; i < r; ++i)
    {
        int l;
        cin >> l;
        defaut.insert(l);
    }

    int n;
    cin >> n;
    { string reste; getline(cin, reste); }

    struct Ligne
    {
        int k;
        string auteur;
        vector<int> deps;
        string texte;
    };
    vector<Ligne> lignes;
    for (int i = 0; i < n; ++i)
    {
        string s;
        getline(cin, s);
        istringstream in(s);
        Ligne l;
        int d;
        in >> l.k >> l.auteur >> d;
        for (int j = 0; j < d; ++j)
        {
            int x;
            in >> x;
            l.deps.push_back(x);
        }
        getline(in, l.texte);
        if (!l.texte.empty() && l.texte[0] == ' ')
            l.texte.erase(0, 1);
        lignes.push_back(l);
    }

    vector<bool> garde(n + 1, true);
    set<int> decisives;
    long long essais = 0, refus = 0;

    for (int idx = n - 1; idx >= 0; --idx)
    {
        int k = lignes[idx].k;
        garde[k] = false;
        ++essais;

        // compilation : une ligne gardee ne peut dependre d'une ligne enlevee
        bool compile = true;
        for (const Ligne &l : lignes)
        {
            if (!garde[l.k])
                continue;
            for (int dep : l.deps)
            {
                if (!garde[dep])
                {
                    compile = false;
                    break;
                }
            }
            if (!compile)
                break;
        }
        if (!compile)
        {
            garde[k] = true;
            ++refus;
            continue;
        }

        // le defaut est-il toujours la ?
        bool defautPresent = true;
        for (int l : defaut)
            if (!garde[l])
            {
                defautPresent = false;
                break;
            }
        if (!defautPresent)
        {
            garde[k] = true;
            decisives.insert(k);
            continue;
        }
    }

    int gardees = 0;
    for (const Ligne &l : lignes)
    {
        if (garde[l.k])
        {
            cout << l.k << " " << l.texte << "\n";
            ++gardees;
        }
    }

    cout << "LIGNES " << gardees << "\n";
    cout << "ESSAIS " << essais << "\n";
    cout << "REFUS " << refus << "\n";
    cout << "DECISIVES";
    if (decisives.empty())
        cout << " AUCUN";
    else
        for (int k : decisives)
            cout << " " << k;
    cout << "\n";

    int plusPetiteApp = -1;
    for (int k : decisives)
    {
        for (const Ligne &l : lignes)
        {
            if (l.k == k && l.auteur == "APP")
            {
                plusPetiteApp = k;
                break;
            }
        }
        if (plusPetiteApp >= 0)
            break;
    }
    if (plusPetiteApp >= 0)
        cout << "VERDICT REGARDEZ_LIGNE " << plusPetiteApp << "\n";
    else
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    return 0;
}
