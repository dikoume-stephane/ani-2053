#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int N;
    cin >> N;

    vector<int> planche; // identifiants
    int prochainId = 1;
    long long occasions = 0, repercutees = 0, recherches = 0;

    string cmd;
    for (int op = 0; op < N; ++op)
    {
        cin >> cmd;
        if (cmd == "AJOUTE")
        {
            planche.push_back(prochainId++);
        }
        else if (cmd == "SUPPRIME")
        {
            int c;
            cin >> c;
            vector<int> idx(c);
            for (int i = 0; i < c; ++i)
                cin >> idx[i];
            ++occasions;
            repercutees += 2LL * c;
            for (int i = c - 1; i >= 0; --i)
                planche.erase(planche.begin() + idx[i]);
        }
        else if (cmd == "MONTE" || cmd == "DESCEND")
        {
            int i;
            cin >> i;
            int j = (cmd == "MONTE") ? i + 1 : i - 1;
            if (i < 0 || j < 0 || i >= (int)planche.size() || j >= (int)planche.size())
                continue;
            swap(planche[i], planche[j]);
            ++occasions;
            repercutees += 2;
        }
        else if (cmd == "DESSINE")
        {
            recherches += (long long)planche.size();
        }
    }

    cout << "ORDRE";
    if (planche.empty())
        cout << " AUCUN";
    else
        for (int id : planche)
            cout << " " << id;
    cout << "\n";
    cout << "OCCASIONS " << occasions << "\n";
    cout << "REPERCUTES " << repercutees << "\n";
    cout << "RECHERCHES " << recherches << "\n";
    return 0;
}
