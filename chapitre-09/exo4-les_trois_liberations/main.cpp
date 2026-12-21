#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int S, V, F;
    cin >> S >> V >> F;
    int N;
    cin >> N;

    vector<int> tab;
    vector<bool> libre(1, true); // libre[id]
    int prochain = 1;
    bool plante = false;

    auto liberer = [&](int id, int fois, const string &opLabel) -> bool
    {
        for (int r = 0; r < fois; ++r)
        {
            if (libre[id])
            { // deja libre
                cout << "PLANTAGE " << opLabel << " TEXTURE " << id << "\n";
                return false;
            }
            libre[id] = true;
        }
        return true;
    };

    for (int op = 1; op <= N; ++op)
    {
        string cmd;
        cin >> cmd;
        if (cmd == "AJOUTE")
        {
            tab.push_back(prochain);
            libre.push_back(false);
            ++prochain;
        }
        else if (cmd == "SUPPRIME")
        {
            int i;
            cin >> i;
            int id = tab[i];
            if (!liberer(id, S, to_string(op)))
            {
                plante = true;
                break;
            }
            tab.erase(tab.begin() + i);
        }
        else if (cmd == "VIDE")
        {
            for (int id : tab)
            {
                if (!liberer(id, V, to_string(op)))
                {
                    plante = true;
                    break;
                }
            }
            if (plante)
                break;
            tab.clear();
        }
    }

    if (!plante)
    {
        for (int id : tab)
        {
            if (!liberer(id, F, "FIN"))
            {
                plante = true;
                break;
            }
        }
    }

    if (plante)
        return 0;

    int creees = prochain - 1;
    int fuites = 0;
    vector<int> perdues;
    for (int id = 1; id <= creees; ++id)
        if (!libre[id])
        {
            ++fuites;
            perdues.push_back(id);
        }
    cout << "CREEES " << creees << "\n";
    cout << "FUITES " << fuites << "\n";
    cout << "PERDUES";
    if (perdues.empty())
        cout << " AUCUN";
    else
        for (int id : perdues)
            cout << " " << id;
    cout << "\n";
    return 0;
}
