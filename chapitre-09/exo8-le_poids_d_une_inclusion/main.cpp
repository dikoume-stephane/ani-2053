#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

static bool EstCpp(const string &n)
{
    return n.size() > 4 && n.compare(n.size() - 4, 4, ".cpp") == 0;
}

int main()
{
    int N;
    cin >> N;
    vector<string> noms(N);
    map<string, vector<string>> inc;
    for (int i = 0; i < N; ++i)
    {
        int k;
        cin >> noms[i] >> k;
        vector<string> v(k);
        for (int j = 0; j < k; ++j) cin >> v[j];
        inc[noms[i]] = v;
    }

    // Inverser : pour chaque fichier, les fichiers qui l'incluent directement
    map<string, vector<string>> inclusPar;
    set<string> connus(noms.begin(), noms.end());
    for (const auto &p : inc)
    {
        for (const string &d : p.second)
            if (connus.count(d))
                inclusPar[d].push_back(p.first);
    }

    auto recompiler = [&](const string &f) -> int
    {
        set<string> vus;
        vector<string> pile;
        pile.push_back(f);
        vus.insert(f);
        while (!pile.empty())
        {
            string cur = pile.back();
            pile.pop_back();
            auto it = inclusPar.find(cur);
            if (it == inclusPar.end())
                continue;
            for (const string &q : it->second)
            {
                if (vus.insert(q).second)
                    pile.push_back(q);
            }
        }
        int cpp = 0;
        for (const string &v : vus)
            if (EstCpp(v))
                ++cpp;
        return cpp;
    };

    int Q;
    cin >> Q;
    for (int i = 0; i < Q; ++i)
    {
        string f;
        cin >> f;
        cout << f << " " << recompiler(f) << "\n";
    }

    string meilleur;
    int maxi = -1;
    for (const string &n : noms)
    {
        if (EstCpp(n))
            continue;
        int r = recompiler(n);
        if (r > maxi)
        {
            maxi = r;
            meilleur = n;
        }
    }
    if (meilleur.empty())
        cout << "PLUS_LOURD AUCUN\n";
    else
        cout << "PLUS_LOURD " << meilleur << " " << maxi << "\n";
    return 0;
}
