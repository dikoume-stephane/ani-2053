#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string mot;
    int k;
    cin >> mot >> k;
    set<string> intouchables;
    for (int i = 0; i < k; ++i)
    {
        string x;
        cin >> x;
        intouchables.insert(x);
    }

    int n;
    cin >> n;

    int purs = 0, aRevoir = 0, filetsAPoser = 0;
    vector<string> prets;

    for (int i = 0; i < n; ++i)
    {
        string nom;
        cin >> nom;
        int b;
        cin >> b;
        vector<string> besoins(b);
        for (int j = 0; j < b; ++j)
            cin >> besoins[j];
        int t;
        cin >> t;
        vector<string> parties(t);
        for (int j = 0; j < t; ++j)
            cin >> parties[j];
        int e;
        cin >> e;

        // LIEU
        string lieu = "FICHIER_PUR";
        bool glue = false, decouper = false;
        for (const string &bes : besoins)
        {
            if (bes == "FENETRE" || bes == "SOURIS" || bes == "CLAVIER" || bes == "GPU")
                glue = true;
            if (bes == "DISQUE" || bes == "HORLOGE" || bes == "RESEAU")
                decouper = true;
        }
        if (glue)
            lieu = "GLUE";
        else if (decouper)
            lieu = "DECOUPER";

        // TOUCHE
        string touche = "INTACT";
        for (const string &p : parties)
        {
            if (intouchables.count(p))
            {
                touche = "REVOIR " + p;
                break;
            }
        }

        string filet = (e == 0) ? "FILET_D_ABORD" : "FILET_EXISTANT";

        if (lieu == "FICHIER_PUR")
            ++purs;
        if (touche != "INTACT")
            ++aRevoir;
        if (filet == "FILET_D_ABORD")
            ++filetsAPoser;
        if (touche == "INTACT" && filet == "FILET_EXISTANT")
            prets.push_back(nom);

        cout << nom << " " << lieu << " " << touche << " " << filet << "\n";
    }

    cout << "PURS " << purs << "\n";
    cout << "A_REVOIR " << aRevoir << "\n";
    cout << "FILETS_A_POSER " << filetsAPoser << "\n";
    cout << "PRETS";
    if (prets.empty())
        cout << " AUCUN";
    else
        for (const string &s : prets)
            cout << " " << s;
    cout << "\n";
    return 0;
}
