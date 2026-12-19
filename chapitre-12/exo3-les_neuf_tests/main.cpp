#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Fautes {
    bool sansSalete = false, depuisModif = false;
    bool savedGardeTemps = false, savedGardeSalete = false;
    bool strict = false, zeroIgnore = false, negatifCompte = false;
    bool secoursFixe = false, secoursEstDoc = false, sansNomVide = false;
};

struct Composant {
    float I;
    float E = 0;
    bool change = false;
    Fautes f;

    void Touch() { change = true; if (f.depuisModif) E = 0; }
    bool Tick(float d) {
        if (f.zeroIgnore && d <= 0) return false;
        if (d > 0) E += d;
        else if (f.negatifCompte) E += d;
        bool changeOk = f.sansSalete ? true : change;
        bool tempsOk = f.strict ? (E > I) : (E >= I);
        return changeOk && tempsOk;
    }
    void Saved() {
        if (!f.savedGardeSalete) change = false;
        if (!f.savedGardeTemps) E = 0;
    }
    string Secours(const string &doc) const {
        if (f.secoursFixe) return "secours.nkref.auto";
        if (f.secoursEstDoc) return doc;
        if (f.sansNomVide && doc.empty()) return "";
        if (doc.empty()) return "planche-sans-nom.nkref.auto";
        return doc + ".auto";
    }
};

static bool JamaisVrai(Composant &c, int k) {
    for (int i = 0; i < k; ++i)
        if (c.Tick(1.0f)) return false;
    return true;
}

int main() {
    string ligne;
    int detectes = 0, nonDetectes = 0;
    vector<string> angleMort;

    while (getline(cin, ligne)) {
        if (ligne.empty()) continue;
        istringstream in(ligne);
        string nom;
        in >> nom;
        Fautes f;
        bool fautive = false;
        string mot;
        while (in >> mot) {
            if (mot == "AUCUN") continue;
            fautive = true;
            if (mot == "SANS_SALETE") f.sansSalete = true;
            else if (mot == "DEPUIS_MODIF") f.depuisModif = true;
            else if (mot == "SAVED_GARDE_TEMPS") f.savedGardeTemps = true;
            else if (mot == "SAVED_GARDE_SALETE") f.savedGardeSalete = true;
            else if (mot == "STRICT") f.strict = true;
            else if (mot == "ZERO_IGNORE") f.zeroIgnore = true;
            else if (mot == "NEGATIF_COMPTE") f.negatifCompte = true;
            else if (mot == "SECOURS_FIXE") f.secoursFixe = true;
            else if (mot == "SECOURS_EST_DOC") f.secoursEstDoc = true;
            else if (mot == "SANS_NOM_VIDE") f.sansNomVide = true;
        }

        vector<int> echecs;
        auto faire = [&](int numero, bool ok) { if (!ok) echecs.push_back(numero); };

        { Composant c{60.0f}; c.f = f;
          faire(1, JamaisVrai(c, 3600)); }

        { Composant c{60.0f}; c.f = f; c.Touch();
          bool jamais = JamaisVrai(c, 59);
          bool suivant = c.Tick(1.0f);
          faire(2, jamais); faire(3, suivant); }

        { Composant c{60.0f}; c.f = f; c.Touch();
          for (int i = 0; i < 60; ++i) c.Tick(1.0f);
          c.Saved();
          faire(4, JamaisVrai(c, 120));
          c.Touch();
          faire(5, c.Tick(0.0f)); }

        { Composant c{10.0f}; c.f = f; c.Touch(); c.Saved();
          faire(6, JamaisVrai(c, 100)); }

        { Composant c{60.0f}; c.f = f;
          string doc = "D:/planches/personnages.nkref";
          string s = c.Secours(doc);
          faire(7, s != doc);
          faire(8, s.compare(0, doc.size(), doc) == 0);
          faire(9, !c.Secours("").empty()); }

        if (echecs.empty()) {
            cout << nom << " PASSE\n";
            if (fautive) { ++nonDetectes; angleMort.push_back(nom); }
        } else {
            cout << nom << " ECHOUE";
            for (int e : echecs) cout << " " << e;
            cout << "\n";
            if (fautive) ++detectes;
        }
    }

    cout << "DETECTES " << detectes << "\n";
    cout << "NON_DETECTES " << nonDetectes << "\n";
    cout << "ANGLE_MORT";
    if (angleMort.empty()) cout << " AUCUN";
    else for (const string &s : angleMort) cout << " " << s;
    cout << "\n";
    return 0;
}
