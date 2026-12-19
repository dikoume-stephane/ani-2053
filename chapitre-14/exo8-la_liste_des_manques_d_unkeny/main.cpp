#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int n;
    cin >> n;

    vector<string> maintenant, decouper, enPassant, jamais;
    int offerts = 0, dettes = 0, ecartes = 0;

    for (int i = 0; i < n; ++i)
    {
        string genre;
        cin >> genre;
        if (genre == "QUESTION")
        {
            string nom, reponse, valeur, cout_;
            cin >> nom >> reponse >> valeur >> cout_;
            if (reponse == "OUI")
            {
                ++offerts;
            }
            else
            {
                if (valeur == "FORTE" && cout_ == "FAIBLE")
                    maintenant.push_back(nom);
                else if (valeur == "FORTE" && cout_ == "ELEVE")
                    decouper.push_back(nom);
                else if (valeur == "FAIBLE" && cout_ == "FAIBLE")
                    enPassant.push_back(nom);
                else
                    jamais.push_back(nom);
            }
        }
        else
        {
            string nom;
            cin >> nom;
            if (genre == "DETTE")
                ++dettes;
            else
                ++ecartes;
        }
    }

    for (const string &s : maintenant)
        cout << s << " MAINTENANT\n";
    for (const string &s : decouper)
        cout << s << " DECOUPER\n";
    for (const string &s : enPassant)
        cout << s << " EN_PASSANT\n";
    for (const string &s : jamais)
        cout << s << " JAMAIS\n";

    int manques = (int)(maintenant.size() + decouper.size() + enPassant.size() + jamais.size());
    cout << "OFFERTS " << offerts << "\n";
    cout << "MANQUES " << manques << "\n";
    cout << "DETTES " << dettes << "\n";
    cout << "ECARTES " << ecartes << "\n";

    cout << "LISTE ";
    if (manques == 0)
        cout << "VIDE\n";
    else if (manques >= 3 && jamais.empty())
        cout << "SANS_REFUS\n";
    else
        cout << "DECIDEE\n";
    return 0;
}
