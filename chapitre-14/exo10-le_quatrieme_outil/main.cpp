#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    vector<long long> minutes;
    vector<string> actions;

    long long minute;
    string action;
    while (cin >> minute >> action)
    {
        minutes.push_back(minute);
        actions.push_back(action);
        if (action == "FIN")
            break;
    }

    long long duree[5] = {0, 0, 0, 0, 0}; // MESURE CARTE LISTE PROPOSITION SOURCE
    auto indice = [](const string &a) -> int
    {
        if (a == "MESURE")
            return 0;
        if (a == "CARTE")
            return 1;
        if (a == "LISTE")
            return 2;
        if (a == "PROPOSITION")
            return 3;
        if (a == "SOURCE")
            return 4;
        return -1;
    };

    for (size_t i = 0; i + 1 < actions.size(); ++i)
    {
        int idx = indice(actions[i]);
        if (idx < 0)
            continue;
        duree[idx] += minutes[i + 1] - minutes[i];
    }

    long long premiereCarte = -1;
    for (size_t i = 0; i < actions.size(); ++i)
    {
        if (actions[i] == "CARTE")
        {
            premiereCarte = minutes[i];
            break;
        }
    }

    int apparition[4] = {-1, -1, -1, -1};
    for (size_t i = 0; i < actions.size(); ++i)
    {
        int idx = indice(actions[i]);
        if (idx >= 0 && idx < 4 && apparition[idx] < 0)
            apparition[idx] = (int)i;
    }
    int livrables = 0;
    for (int i = 0; i < 4; ++i)
        if (apparition[i] >= 0)
            ++livrables;

    long long sourceAvantCarte = 0;
    for (size_t i = 0; i + 1 < actions.size(); ++i)
    {
        if (actions[i] == "SOURCE" && (premiereCarte < 0 || minutes[i] < premiereCarte))
            sourceAvantCarte += minutes[i + 1] - minutes[i];
    }

    long long temps = minutes.empty() ? 0 : minutes.back() - minutes.front();

    string verdict;
    bool ordreOk = apparition[0] >= 0 && apparition[1] >= 0 &&
                   apparition[2] >= 0 && apparition[3] >= 0 &&
                   apparition[0] < apparition[1] && apparition[1] < apparition[2] &&
                   apparition[2] < apparition[3];
    if (livrables < 4)
        verdict = "INCOMPLET";
    else if (!ordreOk)
        verdict = "DESORDRE";
    else if (sourceAvantCarte > 0)
        verdict = "SOURCE_TROP_TOT";
    else if (temps > 120)
        verdict = "HORS_TEMPS";
    else
        verdict = "METHODE_TENUE";

    cout << "MESURE " << duree[0] << "\n";
    cout << "CARTE " << duree[1] << "\n";
    cout << "LISTE " << duree[2] << "\n";
    cout << "PROPOSITION " << duree[3] << "\n";
    cout << "SOURCE " << duree[4] << "\n";
    cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << "\n";
    cout << "LIVRABLES " << livrables << "\n";
    cout << "TEMPS " << temps << "\n";
    cout << "VERDICT " << verdict << "\n";
    return 0;
}
