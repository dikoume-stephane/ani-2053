#include <iostream>
#include <string>

using namespace std;

int main()
{
    string mot;
    long long I;
    string document;
    cin >> mot >> I;
    cin >> mot >> document;

    long long E = 0, t = 0;
    bool change = false;
    bool disqueOk = true;
    long long sauvegardes = 0, echecs = 0;

    string cmd;
    while (cin >> cmd)
    {
        if (cmd == "TOUCH")
        {
            change = true;
        }
        else if (cmd == "TICK")
        {
            long long d;
            cin >> d;
            if (d > 0)
            {
                E += d;
                t += d;
            }
            if (change && E >= I)
            {
                if (disqueOk)
                {
                    cout << t << " SECOURS\n";
                    ++sauvegardes;
                    change = false;
                    E = 0;
                }
                else
                {
                    cout << t << " ECHEC\n";
                    ++echecs;
                }
            }
        }
        else if (cmd == "CTRL_S")
        {
            if (disqueOk)
            {
                cout << t << " MANUELLE\n";
                change = false;
                E = 0;
            }
            else
            {
                cout << t << " MANUELLE_ECHEC\n";
                ++echecs;
            }
        }
        else if (cmd == "DISQUE")
        {
            string etat;
            cin >> etat;
            disqueOk = (etat == "OK");
        }
    }

    string secoursNom;
    if (document == "-")
        secoursNom = "planche-sans-nom.nkref.auto";
    else
        secoursNom = document + ".auto";

    cout << "SAUVEGARDES " << sauvegardes << "\n";
    cout << "ECHECS " << echecs << "\n";
    cout << "EN_ATTENTE " << (change ? "OUI" : "NON") << "\n";
    cout << "SECOURS_NOM " << secoursNom << "\n";
    return 0;
}
