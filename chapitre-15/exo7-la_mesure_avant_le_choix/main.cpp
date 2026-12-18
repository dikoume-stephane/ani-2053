#include <iostream>

using namespace std;

int main()
{
    long long taille, profondeur, budget;
    cin >> taille >> profondeur >> budget;

    long long n;
    long long planches = 0;
    const long long MIO = 1048576;

    while (cin >> n)
    {
        ++planches;
        long long coutOctets = taille * n * profondeur;

        // Arrondi au centième, une moitié exacte vers le haut.
        // MIO = 1 048 576, donc cout * 100 / MIO, arrondi demi-supérieur :
        // floor((cout * 100 * 2 + MIO) / (2 * MIO))
        long long centiemes = (coutOctets * 200 + MIO) / (2 * MIO);

        cout << n << " COUT " << coutOctets << " MIO " << (centiemes / 100)
             << "." << (centiemes % 100 < 10 ? "0" : "") << (centiemes % 100)
             << " VERDICT " << (coutOctets <= budget ? "INSTANTANE" : "INVERSE")
             << "\n";
    }

    long long parElement = taille * profondeur;
    long long seuil = budget / parElement;

    cout << "PLANCHES " << planches << "\n";
    cout << "PAR_ELEMENT " << parElement << "\n";
    cout << "SEUIL " << seuil << "\n";
    return 0;
}
