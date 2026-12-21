#include <cmath>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Image
{
    string nom;
    double x, y, larg, haut, echelle;
};

static bool Touche(const Image &im, double px, double py)
{
    double demiW = im.larg * im.echelle / 2.0;
    double demiH = im.haut * im.echelle / 2.0;
    return fabs(px - im.x) <= demiW && fabs(py - im.y) <= demiH;
}

int main()
{
    int N;
    cin >> N;
    vector<Image> images(N);
    for (int i = 0; i < N; ++i)
    {
        cin >> images[i].nom >> images[i].x >> images[i].y >> images[i].larg >> images[i].haut >> images[i].echelle;
    }

    int Q;
    cin >> Q;
    long long erreurs = 0;
    for (int k = 1; k <= Q; ++k)
    {
        double px, py;
        cin >> px >> py;
        string A = "AUCUN", B = "AUCUN";
        for (int i = 0; i < N; ++i)
            if (Touche(images[i], px, py))
            {
                B = images[i].nom;
                break;
            }
        for (int i = N - 1; i >= 0; --i)
            if (Touche(images[i], px, py))
            {
                A = images[i].nom;
                break;
            }
        if (A != B)
            ++erreurs;
        cout << "CLIC " << k << " " << A << " " << B << "\n";
    }
    cout << "ERREURS " << erreurs << "\n";
    return 0;
}
