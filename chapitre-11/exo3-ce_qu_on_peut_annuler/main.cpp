#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    vector<string> pile;     // ce que l'utilisateur attend, une entree par operation
    vector<int> traitsOutil; // liste des traits presents
    int numTrait = 0;
    int k = 0;
    long long justes = 0, riens = 0, trahis = 0, annulables = 0, ops = 0;

    string cmd;
    while (cin >> cmd)
    {
        if (cmd == "DEPOSE" || cmd == "DEPLACE" || cmd == "SUPPRIME" || cmd == "MIROIR")
        {
            string nom;
            cin >> nom;
            pile.push_back(cmd + " " + nom);
            ++ops;
        }
        else if (cmd == "RANGE")
        {
            pile.push_back("RANGE");
            ++ops;
        }
        else if (cmd == "TRAIT")
        {
            ++numTrait;
            pile.push_back("TRAIT " + to_string(numTrait));
            traitsOutil.push_back(numTrait);
            ++ops;
            ++annulables;
        }
        else if (cmd == "EFFACE")
        {
            pile.push_back("EFFACE");
            traitsOutil.clear();
            ++ops;
        }
        else if (cmd == "ANNULE")
        {
            ++k;
            string attendu = "AUCUNE";
            if (!pile.empty())
            {
                attendu = pile.back();
                pile.pop_back();
            }
            string obtenu = "RIEN";
            if (!traitsOutil.empty())
            {
                obtenu = "TRAIT " + to_string(traitsOutil.back());
                traitsOutil.pop_back();
            }
            string verdict;
            if (obtenu == attendu || (attendu == "AUCUNE" && obtenu == "RIEN"))
            {
                verdict = "JUSTE";
                ++justes;
            }
            else if (obtenu == "RIEN")
            {
                verdict = "RIEN";
                ++riens;
            }
            else
            {
                verdict = "TRAHI";
                ++trahis;
            }
            cout << "ANNULE " << k << " ATTENDU " << attendu << " OBTENU " << obtenu << " " << verdict << "\n";
        }
    }

    cout << "JUSTES " << justes << "\n";
    cout << "RIENS " << riens << "\n";
    cout << "TRAHIS " << trahis << "\n";
    cout << "ANNULABLES " << annulables << " SUR " << ops << "\n";
    return 0;
}
