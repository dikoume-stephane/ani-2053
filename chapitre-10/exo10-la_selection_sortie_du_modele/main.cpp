#include <algorithm>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Scene
{
    vector<string> planche;
    vector<bool> drapeau; // DANS_ITEM
    set<int> indexSel;    // PAR_INDEX
    set<string> nomSel;   // PAR_ID
};

static void Ajout(vector<string> &p, vector<bool> &d, const string &nom)
{
    p.push_back(nom);
    d.push_back(false);
}

int main()
{
    vector<string> ops;
    string ligne;
    while (getline(cin, ligne))
    {
        if (!ligne.empty())
            ops.push_back(ligne);
    }

    Scene dans, parIndex, parId;


    for (const string &op : ops)
    {
        istringstream in(op);
        string cmd;
        in >> cmd;
        if (cmd == "AJOUTE")
        {
            string nom;
            in >> nom;
            Ajout(dans.planche, dans.drapeau, nom);
            Ajout(parIndex.planche, parIndex.drapeau, nom);
            Ajout(parId.planche, parId.drapeau, nom);
        }
        else if (cmd == "CLIC" || cmd == "AJOUTE_SEL")
        {
            int i;
            in >> i;
            auto choisir = [&](Scene &s, auto effacer, auto ajouter)
            {
                if (cmd == "CLIC")
                    effacer(s);
                if (i >= 0 && i < (int)s.planche.size())
                    ajouter(s, i);
            };
            choisir(dans, [](Scene &s)
                    { for (size_t k = 0; k < s.drapeau.size(); ++k) s.drapeau[k] = false; }, [](Scene &s, int i)
                    { s.drapeau[i] = true; });
            choisir(parIndex, [](Scene &s)
                    { s.indexSel.clear(); }, [](Scene &s, int i)
                    { s.indexSel.insert(i); });
            choisir(parId, [](Scene &s)
                    { s.nomSel.clear(); }, [](Scene &s, int i)
                    { s.nomSel.insert(s.planche[i]); });
        }
        else if (cmd == "ECHANGE")
        {
            int i, j;
            in >> i >> j;
            auto echanger = [&](Scene &s)
            {
                if (i >= 0 && j >= 0 && i < (int)s.planche.size() && j < (int)s.planche.size())
                {
                    swap(s.planche[i], s.planche[j]);
                    swap(s.drapeau[i], s.drapeau[j]);
                }
            };
            echanger(dans);
            echanger(parIndex);
            echanger(parId);
        }
        else if (cmd == "RETIRE")
        {
            int i;
            in >> i;
            auto retirer = [&](Scene &s)
            {
                if (i >= 0 && i < (int)s.planche.size())
                {
                    s.planche.erase(s.planche.begin() + i);
                    s.drapeau.erase(s.drapeau.begin() + i);
                }
            };
            retirer(dans);
            retirer(parIndex);
            retirer(parId);
        }
        else if (cmd == "SUPPRIME")
        {
            auto supprimer = [&](Scene &s, bool parNom, bool parDrapeau)
            {
                vector<string> np;
                vector<bool> nd;
                for (size_t k = 0; k < s.planche.size(); ++k)
                {
                    bool choisi = parDrapeau ? s.drapeau[k]
                                             : (parNom ? (s.nomSel.count(s.planche[k]) > 0)
                                                       : (s.indexSel.count((int)k) > 0));
                    if (!choisi)
                    {
                        np.push_back(s.planche[k]);
                        nd.push_back(s.drapeau[k]);
                    }
                }
                s.planche = np;
                s.drapeau = nd;
                s.indexSel.clear();
                s.nomSel.clear();
            };
            supprimer(dans, false, true);
            supprimer(parIndex, false, false);
            supprimer(parId, true, false);
        }
    }

    auto liste = [](const vector<string> &v)
    {
        string out;
        for (size_t i = 0; i < v.size(); ++i)
        {
            if (i)
                out += " ";
            out += v[i];
        }
        return out;
    };
    auto selectionDe = [](const Scene &s)
    {
        vector<string> v;
        for (size_t k = 0; k < s.planche.size(); ++k)
        {
            bool choisi = s.drapeau[k] || s.indexSel.count((int)k) > 0 || s.nomSel.count(s.planche[k]) > 0;
            if (choisi)
                v.push_back(s.planche[k]);
        }
        return v;
    };

    auto afficher = [&](const char *nom, const Scene &s)
    {
        cout << nom << " PLANCHE " << (s.planche.empty() ? "AUCUN" : liste(s.planche)) << "\n";
        vector<string> sel = selectionDe(s);
        cout << nom << " SELECTION " << (sel.empty() ? "AUCUN" : liste(sel)) << "\n";
    };
    afficher("DANS_ITEM", dans);
    afficher("PAR_INDEX", parIndex);
    afficher("PAR_ID", parId);

    vector<string> faux;
    if (parIndex.planche != dans.planche || selectionDe(parIndex) != selectionDe(dans))
        faux.push_back("PAR_INDEX");
    if (parId.planche != dans.planche || selectionDe(parId) != selectionDe(dans))
        faux.push_back("PAR_ID");
    cout << "FAUX";
    if (faux.empty())
        cout << " AUCUN";
    else
        for (const string &f : faux)
            cout << " " << f;
    cout << "\n";
    return 0;
}
