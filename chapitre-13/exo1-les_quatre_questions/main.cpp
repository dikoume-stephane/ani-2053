#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string lb; cin >> lb;
    long long c1, c2, c3, c4;
    cin >> c1 >> c2 >> c3 >> c4;

    int n;
    cin >> n;

    int chezVous = 0, enDessous = 0;
    long long minutes = 0;
    vector<string> plusDuneHeure;

    for (int i = 0; i < n; ++i)
    {
        string nom, lbl, arrive, lu, ailleurs, temoin;
        cin >> nom;
        cin >> lbl >> arrive;
        cin >> lbl >> lu;
        cin >> lbl >> ailleurs;
        cin >> lbl >> temoin;

        string etage;
        int q = 0;
        long long m = 0;
        if (arrive == "NON")
        {
            etage = "CHEZ_VOUS";
            q = 1;
            m = c1;
        }
        else if (lu == "NON")
        {
            etage = "EN_DESSOUS";
            q = 2;
            m = c1 + c2;
        }
        else if (ailleurs == "ECHOUE")
        {
            etage = "EN_DESSOUS";
            q = 3;
            m = c1 + c2 + c3;
        }
        else
        {
            m = c1 + c2 + c3 + c4;
            q = 4;
            etage = (temoin == "REPRODUIT") ? "EN_DESSOUS" : "CHEZ_VOUS";
        }
        if (etage == "CHEZ_VOUS")
            ++chezVous;
        else
            ++enDessous;
        minutes += m;
        if (m > 60)
            plusDuneHeure.push_back(nom);
        cout << nom << " " << etage << " " << q << " " << m << "\n";
    }

    cout << "CHEZ_VOUS " << chezVous << "\n";
    cout << "EN_DESSOUS " << enDessous << "\n";
    cout << "MINUTES " << minutes << "\n";
    cout << "PLUS_D_UNE_HEURE";
    if (plusDuneHeure.empty())
        cout << " AUCUN";
    else
        for (const string &s : plusDuneHeure)
            cout << " " << s;
    cout << "\n";
    return 0;
}
