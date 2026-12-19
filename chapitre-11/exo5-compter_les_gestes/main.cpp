#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Tache
{
    string nom;
    long long debut = 0, min = 0, parjour = 0;
    long long gestes = 0, attente = 0;
};

static string FormatMmSs(long long totalSecondes)
{
    long long m = totalSecondes / 60, s = totalSecondes % 60;
    return to_string(m) + ":" + (s < 10 ? "0" : "") + to_string(s);
}

int main()
{
    bool enCours = false;
    Tache t;
    long long totalJour = 0;

    string ligne;
    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;
        istringstream in(ligne);
        long long instant;
        string cmd;
        if (!(in >> instant >> cmd))
            continue;

        if (cmd == "DEBUT")
        {
            in >> t.nom >> t.min >> t.parjour;
            t.debut = instant;
            t.gestes = 0;
            t.attente = 0;
            enCours = true;
        }
        else if (cmd == "FIN")
        {
            string nom;
            in >> nom;
            long long duree = instant - t.debut;
            long long enTrop = t.gestes > t.min ? t.gestes - t.min : 0;
            long long secondes = (t.attente * t.parjour) / 1000;
            totalJour += secondes;
            cout << t.nom << " GESTES " << t.gestes << " EN_TROP " << enTrop
                 << " DUREE " << duree << " ATTENTE " << t.attente
                 << " JOUR " << FormatMmSs(secondes) << "\n";
            enCours = false;
        }
        else if (cmd == "CLIC" || cmd == "MOLETTE" || cmd == "GLISSE" || cmd == "TOUCHE")
        {
            if (cmd == "TOUCHE")
            {
                string x;
                in >> x;
            }
            if (enCours)
                ++t.gestes;
        }
        else if (cmd == "ATTENTE")
        {
            long long d;
            in >> d;
            if (enCours)
                t.attente += d;
        }
    }

    if (enCours)
        cout << t.nom << " INACHEVEE\n";
    cout << "TOTAL_JOUR " << FormatMmSs(totalJour) << "\n";
    return 0;
}
