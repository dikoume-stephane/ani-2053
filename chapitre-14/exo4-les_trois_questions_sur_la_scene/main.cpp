#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main()
{
    vector<string> membres;
    vector<string> publiques;
    set<string> dejaMembre, dejaPublique;
    set<string> appelants;
    long long corpsEvites = 0;

    string genre;
    while (cin >> genre)
    {
        if (genre == "MEMBRE")
        {
            string nom;
            cin >> nom;
            if (dejaMembre.insert(nom).second)
                membres.push_back(nom);
        }
        else if (genre == "METHODE")
        {
            string nom, acces;
            cin >> nom >> acces;
            if (acces == "PUBLIQUE" && dejaPublique.insert(nom).second)
                publiques.push_back(nom);
        }
        else if (genre == "CORPS")
        {
            string nom;
            long long lignes;
            cin >> nom >> lignes;
            corpsEvites += lignes;
        }
        else if (genre == "APPEL")
        {
            string chemin;
            cin >> chemin;
            appelants.insert(chemin);
        }
    }

    cout << "POSSEDE " << membres.size();
    for (const string &m : membres)
        cout << " " << m;
    cout << "\n";

    cout << "APPELE_PAR ";
    if (appelants.empty())
    {
        cout << "PERSONNE\n";
    }
    else
    {
        bool moteur = false;
        set<string> applis;
        for (const string &a : appelants)
        {
            if (a.rfind("Engine/", 0) == 0 || a.rfind("Kernel/", 0) == 0)
            {
                moteur = true;
            }
            else if (a.rfind("Applications/", 0) == 0)
            {
                size_t p = a.find('/', 13);
                if (p != string::npos)
                    applis.insert(a.substr(13, p - 13));
            }
        }
        if (moteur)
            cout << "MOTEUR\n";
        else if (applis.size() == 1)
            cout << "UNE_APPLICATION " << *applis.begin() << "\n";
        else
            cout << "APPLICATIONS " << applis.size() << "\n";
    }

    cout << "APPELANTS " << appelants.size() << "\n";

    cout << "PROMET " << publiques.size();
    for (const string &m : publiques)
        cout << " " << m;
    cout << "\n";

    cout << "CORPS_EVITES " << corpsEvites << "\n";
    cout << "VERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << "\n";
    return 0;
}
