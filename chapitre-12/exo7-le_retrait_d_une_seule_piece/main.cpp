#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Patch
{
    string nom;
    long long lignes = 0, contacts = 0, touchees = 0;
    bool termine = false;
};

int main()
{
    vector<Patch> patches;
    bool dansFichier = false;
    bool fichierNeuf = false;
    bool enBloc = false;

    string ligne;
    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;
        if (ligne.rfind("PATCH ", 0) == 0)
        {
            Patch p;
            p.nom = ligne.substr(6);
            patches.push_back(p);
            dansFichier = false;
            enBloc = false;
            continue;
        }
        if (ligne.rfind("FICHIER ", 0) == 0)
        {
            // FICHIER nom NEUF|EXISTANT
            size_t dernier = ligne.find_last_of(' ');
            string genre = ligne.substr(dernier + 1);
            fichierNeuf = (genre == "NEUF");
            dansFichier = true;
            enBloc = false;
            continue;
        }
        if (!dansFichier || patches.empty())
            continue;
        char signe = ligne[0];
        Patch &p = patches.back();
        if (signe == '+' || signe == '-')
        {
            ++p.lignes;
            if (!fichierNeuf)
            {
                if (!enBloc)
                {
                    ++p.contacts;
                    enBloc = true;
                }
                if (signe == '-')
                    ++p.touchees;
            }
        }
        else if (signe == '=')
        {
            enBloc = false;
        }
    }

    if (patches.empty())
    {
        cout << "AUCUN\n";
        return 0;
    }

    for (const Patch &p : patches)
    {
        long long risque = p.contacts + p.touchees;
        cout << p.nom << " LIGNES " << p.lignes << " CONTACTS " << p.contacts
             << " TOUCHEES " << p.touchees << " RISQUE " << risque << " VERDICT "
             << (p.touchees == 0 ? "AJOUT" : "MODIFICATION") << "\n";
    }

    size_t plusSur = 0, plusCourt = 0;
    for (size_t i = 1; i < patches.size(); ++i)
    {
        long long r = patches[i].contacts + patches[i].touchees;
        long long rs = patches[plusSur].contacts + patches[plusSur].touchees;
        if (r < rs)
            plusSur = i;
        if (patches[i].lignes < patches[plusCourt].lignes)
            plusCourt = i;
    }
    cout << "LE_PLUS_SUR " << patches[plusSur].nom << "\n";
    cout << "LE_PLUS_COURT " << patches[plusCourt].nom << "\n";
    return 0;
}
