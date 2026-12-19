#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    cin >> n;

    int descendre = 0, contourner = 0, chercher = 0, honnetes = 0;

    for (int i = 0; i < n; ++i) {
        string nom, cle, mDroit, mTemoin, genre, commentaire, reversible, retrait;
        long long correction = 0, livraison = 0, nfichiers = 0;
        cin >> nom;
        cin >> cle >> mDroit;
        cin >> cle >> mTemoin;
        cin >> cle >> genre;
        cin >> cle >> correction;
        cin >> cle >> livraison;
        cin >> cle >> nfichiers;
        cin >> cle >> commentaire;
        cin >> cle >> reversible;
        cin >> cle >> retrait;

        string decision;
        if (mDroit == "NON") decision = "CONTOURNER";
        else if (mTemoin == "NON") decision = "CHERCHER";
        else if (correction > livraison) decision = "CONTOURNER_ET_TICKET";
        else decision = "DESCENDRE";

        cout << nom << " " << decision;

        if (decision == "CONTOURNER" || decision == "CONTOURNER_ET_TICKET") {
            string qualite;
            if (commentaire == "NON") qualite = "SILENCIEUX";
            else if (nfichiers > 1 || reversible == "NON") qualite = "DEUXIEME_COUCHE";
            else if (retrait == "NON") qualite = "SANS_RETRAIT";
            else qualite = "HONNETE";
            cout << " " << qualite;
            if (qualite == "HONNETE") ++honnetes;
            ++contourner;
            if (genre == "CONCEPTION") cout << " ANNONCER";
        } else if (decision == "CHERCHER") {
            ++chercher;
        } else {
            ++descendre;
        }
        cout << "\n";
    }

    cout << "DESCENDRE " << descendre << "\n";
    cout << "CONTOURNER " << contourner << "\n";
    cout << "CHERCHER " << chercher << "\n";
    cout << "HONNETES " << honnetes << "\n";
    return 0;
}
