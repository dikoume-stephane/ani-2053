#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main()
{
    int n;
    cin >> n;

    unordered_map<string, string> contrat;
    for (int i = 0; i < n; ++i)
    {
        string format, propriete, etat;
        cin >> format >> propriete >> etat;
        contrat[format + " " + propriete] = etat;
    }

    int m;
    cin >> m;

    int portees = 0, definitives = 0, revisables = 0, muettes = 0;
    vector<string> aDocumenter;

    for (int i = 0; i < m; ++i)
    {
        string format, propriete;
        cin >> format >> propriete;
        string verdict;
        auto it = contrat.find(format + " " + propriete);
        if (it == contrat.end())
        {
            verdict = "MUET";
            ++muettes;
            bool deja = false;
            for (const string &f : aDocumenter)
            {
                if (f == format)
                    deja = true;
            }
            if (!deja)
                aDocumenter.push_back(format);
        }
        else if (it->second == "LU")
        {
            verdict = "PORTE";
            ++portees;
        }
        else if (it->second == "FORMAT_NON")
        {
            verdict = "PERDU_DEFINITIF";
            ++definitives;
        }
        else
        {
            verdict = "PERDU_REVISABLE";
            ++revisables;
        }
        cout << format << " " << propriete << " " << verdict << "\n";
    }

    cout << "PORTEES " << portees << "\n";
    cout << "DEFINITIVES " << definitives << "\n";
    cout << "REVISABLES " << revisables << "\n";
    cout << "MUETTES " << muettes << "\n";
    cout << "A_DOCUMENTER";
    if (aDocumenter.empty())
    {
        cout << " AUCUN\n";
    }
    else
    {
        for (const string &f : aDocumenter)
            cout << " " << f;
        cout << "\n";
    }
    return 0;
}
