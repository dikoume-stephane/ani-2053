#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

static long long EnSecondes(const string &mmss)
{
    size_t c = mmss.find(':');
    if (c == string::npos)
        return 0;
    return stoll(mmss.substr(0, c)) * 60 + stoll(mmss.substr(c + 1));
}

int main()
{
    int n;
    string mot;
    cin >> mot >> n;

    struct Obs
    {
        long long temps;
        string nom;
    };
    vector<Obs> obs;
    for (int i = 0; i < n; ++i)
    {
        string t, nom;
        cin >> t >> nom;
        obs.push_back({EnSecondes(t), nom});
    }

    int m;
    cin >> mot >> m;
    vector<string> dit;
    set<string> setDit;
    for (int i = 0; i < m; ++i)
    {
        string nom;
        cin >> nom;
        dit.push_back(nom);
        setDit.insert(nom);
    }

    long long horsSeance = 0;
    map<string, pair<long long, long long>> stats; // nom -> (fois, premiere observation)
    set<string> vus;
    vector<string> ordreEntree;

    for (const Obs &o : obs)
    {
        if (o.temps > 20 * 60)
        {
            ++horsSeance;
            continue;
        }
        if (!stats.count(o.nom))
        {
            stats[o.nom] = {0, o.temps};
            ordreEntree.push_back(o.nom);
        }
        stats[o.nom].first += 1;
        if (o.temps < stats[o.nom].second)
            stats[o.nom].second = o.temps;
        vus.insert(o.nom);
    }

    vector<string> noms = ordreEntree;
    sort(noms.begin(), noms.end(), [&](const string &a, const string &b)
         {
        const auto &sa = stats[a], &sb = stats[b];
        if (sa.first != sb.first) return sa.first > sb.first;
        if (sa.second != sb.second) return sa.second < sb.second;
        return find(ordreEntree.begin(), ordreEntree.end(), a) < find(ordreEntree.begin(), ordreEntree.end(), b); });

    long long totalFois = 0, nonDitsFois = 0;
    long long nonDits = 0;
    for (const string &nom : noms)
    {
        long long fois = stats[nom].first;
        bool estDit = setDit.count(nom) > 0;
        cout << nom << " " << fois << " " << (estDit ? "DIT" : "NON_DIT") << "\n";
        totalFois += fois;
        if (!estDit)
        {
            ++nonDits;
            nonDitsFois += fois;
        }
    }

    cout << "NON_DITS " << nonDits << "\n";
    long long part = totalFois > 0 ? (100 * nonDitsFois) / totalFois : 0;
    cout << "PART_NON_DITE " << part << "\n";

    cout << "DIT_SANS_VU";
    bool un = false;
    for (const string &nom : dit)
    {
        if (!vus.count(nom))
        {
            cout << " " << nom;
            un = true;
        }
    }
    if (!un)
        cout << " AUCUN";
    cout << "\n";
    cout << "HORS_SEANCE " << horsSeance << "\n";
    return 0;
}
