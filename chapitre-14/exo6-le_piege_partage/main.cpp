#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<string> ordre;
    map<string, set<string>> applications;
    map<string, int> commentaires;

    for (int i = 0; i < n; ++i)
    {
        string application, lieu, etiquette;
        cin >> application >> lieu >> etiquette;
        if (applications.find(etiquette) == applications.end())
            ordre.push_back(etiquette);
        applications[etiquette].insert(application);
        commentaires[etiquette]++;
    }

    int m;
    cin >> m;

    // Pour chaque etiquette, la meilleure correction (le moins d'appelants ;
    // a egalite, la premiere donnee).
    map<string, pair<string, long long>> meilleure;
    for (int i = 0; i < m; ++i)
    {
        string etiquette, endroit;
        long long appelants;
        cin >> etiquette >> endroit >> appelants;
        auto it = meilleure.find(etiquette);
        if (it == meilleure.end() || appelants < it->second.second)
            meilleure[etiquette] = make_pair(endroit, appelants);
    }

    int biblio = 0, locaux = 0, evites = 0;
    long long casseTotal = 0;

    for (const string &e : ordre)
    {
        int k = (int)applications[e].size();
        if (k >= 2)
        {
            ++biblio;
            evites += commentaires[e];
            cout << e << " BIBLIOTHEQUE " << k;
            auto it = meilleure.find(e);
            if (it == meilleure.end())
            {
                cout << " CORRIGER AUCUN\n";
            }
            else
            {
                cout << " CORRIGER " << it->second.first << " CASSE "
                     << it->second.second << "\n";
                casseTotal += it->second.second;
            }
        }
        else
        {
            ++locaux;
            cout << e << " LOCAL " << k << "\n";
        }
    }

    cout << "BIBLIOTHEQUE " << biblio << "\n";
    cout << "LOCAUX " << locaux << "\n";
    cout << "COMMENTAIRES_EVITES " << evites << "\n";
    cout << "CASSE_TOTAL " << casseTotal << "\n";
    return 0;
}
