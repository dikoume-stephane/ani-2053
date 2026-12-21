#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

int main()
{
    vector<vector<string>> blocs(1);      // blocs ouverts : liste des objets declares dans le bloc
    vector<pair<string, string>> depends; // (a, b)
    map<string, bool> libre;
    bool plante = false;

    auto liberer = [&](const string &a, const string &type) -> bool
    {
        if (libre[a])
            return true; // deja libre : on ne refait rien
        for (const auto &d : depends)
        {
            if (d.first == a && libre[d.second])
            {
                cout << "PLANTAGE " << a << " " << d.second << "\n";
                return false;
            }
        }
        libre[a] = true;
        cout << type << " " << a << "\n";
        return true;
    };

    string ligne;
    while (!plante && getline(cin, ligne))
    {
        if (ligne.empty())
            continue;
        if (ligne == "{")
        {
            blocs.push_back({});
        }
        else if (ligne == "}")
        {
            if (blocs.size() > 1)
            {
                auto &b = blocs.back();
                for (int i = (int)b.size() - 1; i >= 0 && !plante; --i)
                    if (!liberer(b[i], "DETRUIT"))
                        plante = true;
                blocs.pop_back();
            }
        }
        else
        {
            size_t sp = ligne.find(' ');
            string cmd = ligne.substr(0, sp);
            string rest = sp == string::npos ? "" : ligne.substr(sp + 1);
            if (cmd == "DECL")
            {
                blocs.back().push_back(rest);
            }
            else if (cmd == "DEPEND")
            {
                size_t sp2 = rest.find(' ');
                depends.push_back({rest.substr(0, sp2), rest.substr(sp2 + 1)});
            }
            else if (cmd == "FERME")
            {
                if (!liberer(rest, "FERME"))
                    plante = true;
            }
        }
    }

    // fin de l'entree : fermer tous les blocs restants
    while (!plante && !blocs.empty())
    {
        auto &b = blocs.back();
        for (int i = (int)b.size() - 1; i >= 0 && !plante; --i)
            if (!liberer(b[i], "DETRUIT"))
                plante = true;
        blocs.pop_back();
    }

    if (!plante)
        cout << "PROPRE\n";
    return 0;
}
