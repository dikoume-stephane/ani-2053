#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static vector<string> LireListe(const string &s)
{
    istringstream in(s);
    vector<string> out;
    string mot;
    while (in >> mot)
        out.push_back(mot);
    return out;
}

static void SupprimerDescendant(vector<string> &t, const vector<int> &idx)
{
    for (int i = (int)idx.size() - 1; i >= 0; --i)
    {
        int p = idx[i];
        if (p >= 0 && p < (int)t.size())
            t.erase(t.begin() + p);
    }
}

int main()
{
    string ligne;
    vector<string> ajouteTab, supprimeTab, echangeTab;

    if (!getline(cin, ligne))
        return 0;
    {
        auto v = LireListe(ligne);
        for (size_t i = 1; i < v.size(); ++i)
            ajouteTab.push_back(v[i]);
    }
    if (!getline(cin, ligne))
        return 0;
    {
        auto v = LireListe(ligne);
        for (size_t i = 1; i < v.size(); ++i)
            supprimeTab.push_back(v[i]);
    }
    if (!getline(cin, ligne))
        return 0;
    {
        auto v = LireListe(ligne);
        for (size_t i = 1; i < v.size(); ++i)
            echangeTab.push_back(v[i]);
    }

    int N;
    cin >> N;

    vector<string> modele, textures, sources;
    string cmd;
    for (int op = 0; op < N; ++op)
    {
        cin >> cmd;
        if (cmd == "AJOUTE")
        {
            string nom;
            cin >> nom;
            modele.push_back(nom);
            for (const string &t : ajouteTab)
            {
                if (t == "textures")
                    textures.push_back(nom);
                else if (t == "sources")
                    sources.push_back(nom);
            }
        }
        else if (cmd == "SUPPRIME")
        {
            int c;
            cin >> c;
            vector<int> idx(c);
            for (int i = 0; i < c; ++i)
                cin >> idx[i];
            SupprimerDescendant(modele, idx);
            for (const string &t : supprimeTab)
            {
                if (t == "textures")
                    SupprimerDescendant(textures, idx);
                else if (t == "sources")
                    SupprimerDescendant(sources, idx);
            }
        }
        else if (cmd == "MONTE" || cmd == "DESCEND")
        {
            int i;
            cin >> i;
            int j = (cmd == "MONTE") ? i + 1 : i - 1;
            if (i < 0 || j < 0 || i >= (int)modele.size() || j >= (int)modele.size())
                continue;
            swap(modele[i], modele[j]);
            for (const string &t : echangeTab)
            {
                if (t == "textures" && i < (int)textures.size() && j < (int)textures.size())
                    swap(textures[i], textures[j]);
                else if (t == "sources" && i < (int)sources.size() && j < (int)sources.size())
                    swap(sources[i], sources[j]);
            }
        }
    }

    int L = max((int)modele.size(), max((int)textures.size(), (int)sources.size()));
    if (L == 0)
    {
        cout << "DECALES 0\n";
        return 0;
    }

    int decales = 0;
    for (int i = 0; i < L; ++i)
    {
        string m = i < (int)modele.size() ? modele[i] : "-";
        string t = i < (int)textures.size() ? textures[i] : "-";
        string s = i < (int)sources.size() ? sources[i] : "-";
        cout << i << " " << m << " " << t << " " << s << "\n";
        if (m != t || m != s)
            ++decales;
    }
    cout << "DECALES " << decales << "\n";
    return 0;
}
