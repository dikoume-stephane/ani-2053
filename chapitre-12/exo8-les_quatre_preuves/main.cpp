#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string mot;
    long long avant, apres;
    cin >> mot >> avant >> apres;
    long long total, echecs;
    cin >> mot >> total >> echecs;
    int h, w;
    cin >> mot >> h >> w;

    vector<string> imgAvant(h), imgApres(h);
    for (int i = 0; i < h; ++i)
        cin >> imgAvant[i];
    for (int i = 0; i < h; ++i)
        cin >> imgApres[i];

    string usage;
    cin >> mot >> usage;

    int tombe = 0; // numero de la preuve tombee (0 = aucune)
    long long totalCout = 0;
    vector<string> resultat(5);

    // 1. COMPILATION
    if (tombe == 0)
    {
        totalCout += 30;
        if (apres <= avant)
            resultat[1] = "OK";
        else
        {
            resultat[1] = "ECHEC " + to_string(apres - avant);
            tombe = 1;
        }
    }
    // 2. TESTS
    if (tombe == 0)
    {
        totalCout += 60;
        if (total == 0)
        {
            resultat[2] = "ECHEC AUCUN_TEST";
            tombe = 2;
        }
        else if (echecs > 0)
        {
            resultat[2] = "ECHEC " + to_string(echecs);
            tombe = 2;
        }
        else
            resultat[2] = "OK " + to_string(total);
    }
    // 3. CAPTURES
    if (tombe == 0)
    {
        totalCout += 180;
        long long d = 0;
        int l = -1, c = -1;
        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                if (imgAvant[y][x] != imgApres[y][x])
                {
                    ++d;
                    if (l < 0)
                    {
                        l = y + 1;
                        c = x + 1;
                    }
                }
            }
        }
        if (d == 0)
            resultat[3] = "OK";
        else
        {
            resultat[3] = "ECHEC " + to_string(d) + " " + to_string(l) + " " + to_string(c);
            tombe = 3;
        }
    }
    // 4. USAGE
    if (tombe == 0)
    {
        totalCout += 600;
        if (usage == "RAS")
            resultat[4] = "OK";
        else
        {
            resultat[4] = "ECHEC";
            tombe = 4;
        }
    }

    const char *noms[5] = {"", "COMPILATION", "TESTS", "CAPTURES", "USAGE"};
    for (int k = 1; k <= 4; ++k)
    {
        cout << k << " " << noms[k] << " "
             << (resultat[k].empty() ? "NON_JOUEE" : resultat[k]) << "\n";
    }
    cout << "COUT " << totalCout << "\n";
    if (tombe == 0)
        cout << "VERDICT RIEN_CASSE\n";
    else
        cout << "VERDICT CASSE " << tombe << "\n";
    return 0;
}

