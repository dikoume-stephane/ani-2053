#include <iostream>
#include <set>
#include <string>

using namespace std;

int main()
{
    long long n, taille;
    cin >> n >> taille;

    int m;
    cin >> m;

    long long totalInverse = 0, totalInstantane = 0;
    int plusCherees = 0;
    set<string> genres;

    for (int i = 0; i < m; ++i)
    {
        string op;
        cin >> op;
        long long k = 0;
        if (op != "REORDONNER")
            cin >> k;

        long long instantane = n * taille;
        long long inverse = 0;

        if (op == "DEPLACER")
            inverse = 8 + 4 * k;
        else if (op == "TOURNER")
            inverse = 4 + 4 * k;
        else if (op == "REORDONNER")
            inverse = 8;
        else if (op == "SUPPRIMER")
            inverse = k * (taille + 4);
        else if (op == "RANGER")
            inverse = 12 * k;
        else if (op == "AJOUTER")
            inverse = 4 * k;

        bool retenuInverse = inverse < instantane;
        cout << op << " INVERSE " << inverse << " INSTANTANE " << instantane
             << " RETENU " << (retenuInverse ? "INVERSE" : "INSTANTANE") << "\n";

        totalInverse += inverse;
        totalInstantane += instantane;
        if (inverse >= instantane)
            ++plusCherees;
        genres.insert(op);

        if (op == "SUPPRIMER")
            n -= k;
        else if (op == "AJOUTER")
            n += k;
    }

    cout << "TOTAL_INVERSE " << totalInverse << "\n";
    cout << "TOTAL_INSTANTANE " << totalInstantane << "\n";
    cout << "INVERSES_A_ECRIRE " << genres.size() << "\n";
    cout << "PLUS_CHERES " << plusCherees << "\n";
    cout << "ELEMENTS " << n << "\n";
    return 0;
}
