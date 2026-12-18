#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    long long sommets = 0, uv = 0, normales = 0, faces = 0, triangles = 0;
    bool uvUtilisees = false;
    vector<string> objets;

    string ligne;
    while (getline(cin, ligne))
    {
        istringstream in(ligne);
        string mot;
        if (!(in >> mot))
            continue;

        if (mot == "v")
        {
            ++sommets;
        }
        else if (mot == "vt")
        {
            ++uv;
        }
        else if (mot == "vn")
        {
            ++normales;
        }
        else if (mot == "o")
        {
            string nom;
            if (in >> nom)
                objets.push_back(nom);
        }
        else if (mot == "f")
        {
            ++faces;
            long long coins = 0;
            string coin;
            while (in >> coin)
            {
                ++coins;
                // coin : a, a/b, a//c ou a/b/c
                size_t p1 = coin.find('/');
                if (p1 != string::npos)
                {
                    size_t p2 = coin.find('/', p1 + 1);
                    string b;
                    if (p2 == string::npos)
                        b = coin.substr(p1 + 1);
                    else
                        b = coin.substr(p1 + 1, p2 - p1 - 1);
                    if (!b.empty())
                        uvUtilisees = true;
                }
            }
            if (coins >= 3)
                triangles += coins - 2;
        }
        // toute autre ligne est ignorée
    }

    cout << "SOMMETS " << sommets << "\n";
    cout << "UV " << uv << "\n";
    cout << "NORMALES " << normales << "\n";
    cout << "FACES " << faces << "\n";
    cout << "TRIANGLES " << triangles << "\n";
    cout << "UV_UTILISEES " << (uvUtilisees ? "OUI" : "NON") << "\n";
    cout << "OBJETS " << objets.size();
    for (const string &o : objets)
        cout << " " << o;
    cout << "\n";
    return 0;
}
