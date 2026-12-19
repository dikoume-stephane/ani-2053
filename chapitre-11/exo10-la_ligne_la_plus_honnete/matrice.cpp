#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

struct Entree
{
    string nom;
    int valeur, cout;
    string etiquette;
    string genre;
    string cible;
    int ordre;
};

static int RangEtiquette(const string &e)
{
    if (e == "MESUREE")
        return 0;
    if (e == "OBSERVEE")
        return 1;
    return 2;
}

static int RangCase(bool valeurForte, bool coutEleve)
{
    if (valeurForte && !coutEleve)
        return 0; // MAINTENANT
    if (valeurForte && coutEleve)
        return 1; // DECOUPER
    if (!valeurForte && !coutEleve)
        return 2; // EN_PASSANT
    return 3;     // ON_NE_LE_FAIT_PAS
}

int main()
{
    int N;
    cin >> N;
    vector<Entree> entrees;
    for (int i = 0; i < N; ++i)
    {
        Entree e;
        cin >> e.nom >> e.valeur >> e.cout >> e.etiquette >> e.genre;
        e.ordre = i;
        if (e.genre == "SOCLE")
            cin >> e.cible;
        entrees.push_back(e);
    }

    vector<Entree> gardees;
    vector<Entree> ecartees;
    vector<string> raisons;
    for (const Entree &e : entrees)
    {
        if (e.genre == "REECRITURE")
        {
            ecartees.push_back(e);
            raisons.push_back("reecriture");
        }
        else if (e.genre == "CHOIX")
        {
            ecartees.push_back(e);
            raisons.push_back("choix");
        }
        else if (e.etiquette == "-")
        {
            ecartees.push_back(e);
            raisons.push_back("sans_etiquette");
        }
        else
            gardees.push_back(e);
    }

    map<string, int> valeurManque;
    for (const Entree &e : gardees)
        if (e.genre == "MANQUE")
            valeurManque[e.nom] = e.valeur;

    for (Entree &e : gardees)
    {
        if (e.genre == "SOCLE")
        {
            auto it = valeurManque.find(e.cible);
            if (it != valeurManque.end() && it->second > e.valeur)
                e.valeur = it->second;
        }
    }

    struct Ligne
    {
        int caseRang;
        int etiq;
        int valeur;
        int cout;
        int ordre;
        const Entree *e;
    };
    vector<Ligne> lignes;
    for (const Entree &e : gardees)
    {
        bool forte = e.valeur >= 3;
        bool cher = e.cout >= 3;
        lignes.push_back({RangCase(forte, cher), RangEtiquette(e.etiquette), e.valeur, e.cout, e.ordre, &e});
    }

    sort(lignes.begin(), lignes.end(), [](const Ligne &a, const Ligne &b)
         {
        if (a.caseRang != b.caseRang) return a.caseRang < b.caseRang;
        if (a.etiq != b.etiq) return a.etiq < b.etiq;
        if (a.valeur != b.valeur) return a.valeur > b.valeur;
        if (a.cout != b.cout) return a.cout < b.cout;
        return a.ordre < b.ordre; });

    const char *nomsCase[4] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "ON_NE_LE_FAIT_PAS"};
    bool unRefus = false;
    for (const Ligne &l : lignes)
    {
        cout << nomsCase[l.caseRang] << " " << l.e->nom << " " << l.e->etiquette << "\n";
        if (l.caseRang == 3)
            unRefus = true;
    }
    for (size_t i = 0; i < ecartees.size(); ++i)
        cout << "HORS_LISTE " << ecartees[i].nom << " " << raisons[i] << "\n";
    cout << "VERDICT " << (unRefus ? "HONNETE" : "COMPLAISANT") << "\n";
    return 0;
}
