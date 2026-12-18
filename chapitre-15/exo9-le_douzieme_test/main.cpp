#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    long long profondeur, valeur;
    cin >> profondeur >> valeur;

    vector<long long> passe, futur;
    long long dernierGeste = 0;
    long long passes = 0, futurs = 0, empiles = 0, fusionnes = 0, oublies = 0;

    string ordre;
    while (cin >> ordre)
    {
        if (ordre == "AVANT")
        {
            long long g;
            cin >> g;
            if (g != 0 && g == dernierGeste && !passe.empty())
            {
                ++fusionnes;
            }
            else
            {
                dernierGeste = g;
                passe.push_back(valeur);
                ++empiles;
                futur.clear();
                while ((long long)passe.size() > profondeur)
                {
                    passe.erase(passe.begin());
                    ++oublies;
                }
            }
        }
        else if (ordre == "POSER")
        {
            cin >> valeur;
        }
        else if (ordre == "FIN")
        {
            dernierGeste = 0;
        }
        else if (ordre == "ANNULER")
        {
            if (passe.empty())
            {
                cout << "ANNULER RIEN\n";
            }
            else
            {
                futur.push_back(valeur);
                valeur = passe.back();
                passe.pop_back();
                dernierGeste = 0;
                cout << "ANNULER " << valeur << "\n";
            }
        }
        else if (ordre == "REFAIRE")
        {
            if (futur.empty())
            {
                cout << "REFAIRE RIEN\n";
            }
            else
            {
                passe.push_back(valeur);
                valeur = futur.back();
                futur.pop_back();
                dernierGeste = 0;
                cout << "REFAIRE " << valeur << "\n";
            }
        }
        else if (ordre == "VIDER")
        {
            passe.clear();
            futur.clear();
            dernierGeste = 0;
        }
    }

    passes = (long long)passe.size();
    futurs = (long long)futur.size();
    cout << "VALEUR " << valeur << "\n";
    cout << "PASSES " << passes << "\n";
    cout << "FUTURS " << futurs << "\n";
    cout << "EMPILES " << empiles << "\n";
    cout << "FUSIONNES " << fusionnes << "\n";
    cout << "OUBLIES " << oublies << "\n";
    return 0;
}
