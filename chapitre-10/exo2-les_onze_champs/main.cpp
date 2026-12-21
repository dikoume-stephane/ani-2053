#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int N;
    cin >> N;

    long long restent = 0, changes = 0;
    for (int i = 0; i < N; ++i)
    {
        string sId, sx, sy, sEch, sRot, sOpa, sMx, sMy, sWi, sHe, sSel, chemin, sOct;
        cin >> sId >> sx >> sy >> sEch >> sRot >> sOpa >> sMx >> sMy >> sWi >> sHe >> sSel >> chemin >> sOct;
        long long id = stoll(sId);
        long long octets = stoll(sOct);
        bool sel = (sSel == "1");

        if (octets == 0)
        {
            cout << "ITEM " << i + 1 << " SAUTE\n";
            continue;
        }
        ++restent;
        vector<string> champs;
        if (id != 0)
            champs.push_back("id");
        if (sel)
            champs.push_back("selected");
        if (chemin != "-")
            champs.push_back("sourcePath");
        changes += (long long)champs.size();
        cout << "ITEM " << i + 1 << " " << restent;
        if (champs.empty())
            cout << " AUCUN";
        else
            for (const string &c : champs)
                cout << " " << c;
        cout << "\n";
    }

    cout << "RESTENT " << restent << "\n";
    cout << "CHANGES " << changes << "\n";
    return 0;
}
