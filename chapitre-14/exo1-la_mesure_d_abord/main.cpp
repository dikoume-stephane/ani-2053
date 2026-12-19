#include <iostream>
#include <set>
#include <string>

using namespace std;

int main()
{
    int n;
    cin >> n;

    long long fichiers = 0, regles = 0, glue = 0;
    set<string> dossiers;

    for (int i = 0; i < n; ++i)
    {
        string chemin, genre;
        long long lignes;
        cin >> chemin >> lignes >> genre;

        if (genre == "PROJET")
            continue;

        ++fichiers;
        if (genre == "REGLES")
            regles += lignes;
        else
            glue += lignes;

        size_t slash = chemin.find_last_of('/');
        if (slash == string::npos)
            dossiers.insert(".");
        else
            dossiers.insert(chemin.substr(0, slash));
    }

    cout << "FICHIERS " << fichiers << "\n";
    cout << "LIGNES " << regles + glue << "\n";
    cout << "REGLES " << regles << "\n";
    cout << "GLUE " << glue << "\n";

    cout << "RAPPORT ";
    if (regles == 0 && glue == 0)
    {
        cout << "AUCUN\n";
    }
    else if (regles == 0)
    {
        cout << "SANS_REGLES\n";
    }
    else if (glue == 0)
    {
        cout << "SANS_GLUE\n";
    }
    else if (glue >= regles)
    {
        long long k = (2 * glue + regles) / (2 * regles);
        cout << "1:" << k << "\n";
    }
    else
    {
        long long k = (2 * regles + glue) / (2 * glue);
        cout << k << ":1\n";
    }

    cout << "DOSSIERS " << dossiers.size() << "\n";

    cout << "LECTURE ";
    if (fichiers == 0)
        cout << "AUCUNE\n";
    else if (dossiers.size() >= 2)
        cout << "PAR_DOSSIERS\n";
    else
        cout << "BOUT_EN_BOUT\n";

    return 0;
}
