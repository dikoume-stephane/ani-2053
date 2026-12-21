#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int N;
    cin >> N;

    struct M
    {
        string nom;
        bool declareConst;
        bool modifie;
        vector<string> appele;
    };
    vector<M> ms(N);
    map<string, int> idx;
    for (int i = 0; i < N; ++i)
    {
        string dc;
        int k;
        cin >> ms[i].nom >> dc >> ms[i].modifie >> k;
        ms[i].declareConst = (dc == "const");
        idx[ms[i].nom] = i;
        for (int j = 0; j < k; ++j)
        {
            string c;
            cin >> c;
            ms[i].appele.push_back(c);
        }
    }

    // pourraitConst[i] : pas const, modifie==0, et tous les appeles pourraient l'etre (ou le sont deja)
    vector<int> etat(N, 0); // 0 = inconnu, 1 = pourrait, -1 = non
    for (int i = 0; i < N; ++i)
        if (ms[i].declareConst || ms[i].modifie)
            etat[i] = -1;

    bool change = true;
    while (change)
    {
        change = false;
        for (int i = 0; i < N; ++i)
        {
            if (etat[i] != 0)
                continue;
            bool ok = true;
            for (const string &c : ms[i].appele)
            {
                int j = idx[c];
                if (etat[j] == -1 && !ms[j].declareConst)
                {
                    ok = false;
                    break;
                }
            }
            if (ok)
            {
                etat[i] = 1;
                change = true;
            }
        }
    }

    cout << "POURRAIT";
    vector<int> pourrait;
    for (int i = 0; i < N; ++i)
        if (etat[i] == 1)
        {
            pourrait.push_back(i);
        }
    if (pourrait.empty())
        cout << " AUCUN";
    else
        for (int i : pourrait)
            cout << " " << ms[i].nom;
    cout << "\n";

    cout << "RACINES";
    vector<int> racines;
    for (int i : pourrait)
    {
        bool r = true;
        for (const string &c : ms[i].appele)
            if (!ms[idx[c]].declareConst)
            {
                r = false;
                break;
            }
        if (r)
            racines.push_back(i);
    }
    if (racines.empty())
        cout << " AUCUN";
    else
        for (int i : racines)
            cout << " " << ms[i].nom;
    cout << "\n";

    int passes = 0;
    vector<bool> estConst(N);
    for (int i = 0; i < N; ++i)
        estConst[i] = ms[i].declareConst;
    int restants = (int)pourrait.size();
    while (restants > 0)
    {
        vector<int> aDeclarer;
        for (int i : pourrait)
        {
            if (estConst[i])
                continue;
            bool ok = true;
            for (const string &c : ms[i].appele)
                if (!estConst[idx[c]])
                {
                    ok = false;
                    break;
                }
            if (ok)
                aDeclarer.push_back(i);
        }
        for (int i : aDeclarer)
        {
            estConst[i] = true;
            --restants;
        }
        ++passes;
        if (aDeclarer.empty())
            break;
    }
    cout << "PASSES " << passes << "\n";
    return 0;
}
