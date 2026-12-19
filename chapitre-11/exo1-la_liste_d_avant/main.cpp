#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string mot;
    int n;
    cin >> mot >> n;
    vector<string> avant(n);
    set<string> setAvant;
    for (int i = 0; i < n; ++i)
    {
        cin >> avant[i];
        setAvant.insert(avant[i]);
    }

    int c;
    cin >> mot >> c;
    set<string> corrige;
    for (int i = 0; i < c; ++i)
    {
        string s;
        cin >> s;
        corrige.insert(s);
    }

    int a;
    cin >> mot >> a;
    set<string> apres;
    for (int i = 0; i < a; ++i)
    {
        string s;
        cin >> s;
        apres.insert(s);
    }

    int vraies = 0, fausses = 0, oubliees = 0, nouvelles = 0;
    for (int i = 0; i < n; ++i)
    {
        const string &cle = avant[i];
        if (corrige.count(cle))
        {
            cout << i + 1 << " " << cle << " DEVENUE_FAUSSE\n";
            ++fausses;
        }
        else if (apres.count(cle))
        {
            cout << i + 1 << " " << cle << " ENCORE_VRAIE\n";
            ++vraies;
        }
        else
        {
            cout << i + 1 << " " << cle << " OUBLIEE\n";
            ++oubliees;
        }
    }
    for (const string &s : apres)
        if (!setAvant.count(s))
            ++nouvelles;

    long long part = (vraies + oubliees > 0) ? (100LL * oubliees) / (vraies + oubliees) : 0;

    cout << "VRAIES " << vraies << "\n";
    cout << "FAUSSES " << fausses << "\n";
    cout << "OUBLIEES " << oubliees << "\n";
    cout << "NOUVELLES " << nouvelles << "\n";
    cout << "PART_OUBLIEE " << part << "\n";
    return 0;
}
