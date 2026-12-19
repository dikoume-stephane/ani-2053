#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int H;
    cin >> H;
    vector<string> hashes(H);
    // etat[i] = ensemble des fonctions presentes APRES le commit i
    vector<set<string>> etat(H);
    set<string> courant;

    for (int i = 0; i < H; ++i)
    {
        string hash, action;
        int k;
        cin >> hash >> action >> k;
        hashes[i] = hash;
        for (int j = 0; j < k; ++j)
        {
            string f;
            cin >> f;
            if (action == "AJOUTE")
                courant.insert(f);
            else
                courant.erase(f);
        }
        etat[i] = courant;
    }

    int A;
    cin >> A;
    long long mensonges = 0;

    for (int i = 0; i < A; ++i)
    {
        string hash, annonce, fonction;
        cin >> hash >> annonce >> fonction;

        int idxEcrit = 0;
        for (int j = 0; j < H; ++j)
            if (hashes[j] == hash)
            {
                idxEcrit = j;
                break;
            }

        auto estVraie = [&](int idx)
        {
            bool presente = etat[idx].count(fonction) > 0;
            return (annonce == "A_VENIR") ? !presente : presente;
        };

        if (estVraie(H - 1))
        {
            cout << "ANNONCE " << i + 1 << " VRAI\n";
        }
        else
        {
            int h = H - 1;
            while (h > idxEcrit && !estVraie(h - 1))
                --h;
            cout << "ANNONCE " << i + 1 << " MENT " << hashes[h] << "\n";
            ++mensonges;
        }
    }

    cout << "MENSONGES " << mensonges << "\n";
    return 0;
}
