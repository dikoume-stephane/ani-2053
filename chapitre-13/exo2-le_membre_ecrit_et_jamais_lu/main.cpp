#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    vector<string> declares;
    map<string, bool> vu;
    map<string, string> premiereEcriture;
    map<string, bool> aLU;
    map<string, string> getterDuMembre; // getter -> membre
    map<string, bool> getterAppele;
    map<string, bool> ecrit;
    long long ignores = 0;

    string ligne;
    while (getline(cin, ligne))
    {
        istringstream in(ligne);
        string lieu, genre;
        if (!(in >> lieu >> genre))
            continue;
        if (genre == "COMMENTE")
        {
            ++ignores;
            continue;
        }
        if (genre == "DECL")
        {
            string m;
            in >> m;
            if (!vu[m])
            {
                vu[m] = true;
                declares.push_back(m);
            }
        }
        else if (genre == "ECRIT")
        {
            string m;
            in >> m;
            if (!ecrit[m])
            {
                ecrit[m] = true;
                premiereEcriture[m] = lieu;
            }
        }
        else if (genre == "LU")
        {
            string m;
            in >> m;
            aLU[m] = true;
        }
        else if (genre == "GETTER")
        {
            string g, m;
            in >> g >> m;
            getterDuMembre[g] = m;
        }
        else if (genre == "APPEL")
        {
            string g;
            in >> g;
            getterAppele[g] = true;
        }
    }

    int morts = 0;
    for (const string &m : declares)
    {
        bool lit = aLU[m];
        if (!lit)
        {
            for (const auto &g : getterDuMembre)
            {
                if (g.second == m && getterAppele[g.first])
                {
                    lit = true;
                    break;
                }
            }
        }
        if (!ecrit[m])
        {
            cout << m << " JAMAIS_ECRIT\n";
        }
        else if (lit)
        {
            cout << m << " VIVANT\n";
        }
        else
        {
            cout << m << " MORT " << premiereEcriture[m] << "\n";
            ++morts;
        }
    }

    cout << "MORTS " << morts << "\n";
    cout << "IGNORES " << ignores << "\n";
    return 0;
}
