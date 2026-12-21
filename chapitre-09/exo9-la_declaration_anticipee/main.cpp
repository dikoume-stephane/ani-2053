#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int U;
    cin >> U;

    vector<string> ordre;
    map<string, bool> inclure; // besoin de la definition complete ?
    for (int i = 0; i < U; ++i)
    {
        string type, emploi;
        cin >> type >> emploi;
        if (!inclure.count(type))
            ordre.push_back(type);
        if (!inclure.count(type))
            inclure[type] = false;
        if (emploi == "VALEUR" || emploi == "BASE" || emploi == "CORPS" || emploi == "TAILLE")
            inclure[type] = true;
    }

    int A;
    cin >> A;
    set<string> inclusAujourdhui;
    for (int i = 0; i < A; ++i)
    {
        string t;
        cin >> t;
        inclusAujourdhui.insert(t);
    }

    int nbInclure = 0, nbAnticiper = 0, retirees = 0;
    for (const string &t : ordre)
    {
        if (inclure[t])
        {
            cout << t << " INCLURE\n";
            ++nbInclure;
        }
        else
        {
            cout << t << " ANTICIPER\n";
            ++nbAnticiper;
            if (inclusAujourdhui.count(t))
                ++retirees;
        }
    }

    cout << "INCLURE " << nbInclure << "\n";
    cout << "ANTICIPER " << nbAnticiper << "\n";
    cout << "INCLUSIONS_RETIREES " << retirees << "\n";
    return 0;
}
