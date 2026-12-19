#include <iostream>
#include <string>

using namespace std;

int main()
{
    string nom;
    long long proposes = 0, effaces = 0, lectureSeule = 0;

    while (cin >> nom)
    {
        string mot, docS, secoursS, verrouS;
        cin >> mot >> docS;
        cin >> mot >> secoursS;
        cin >> mot >> verrouS;

        if (verrouS == "PRIS")
        {
            cout << nom << " LECTURE_SEULE\n";
            ++lectureSeule;
            continue;
        }
        bool aDoc = (docS != "-");
        bool aSecours = (secoursS != "-");

        if (!aSecours)
        {
            if (aDoc)
                cout << nom << " OUVRIR_DOCUMENT\n";
            else
                cout << nom << " PLANCHE_VIDE\n";
            continue;
        }
        if (!aDoc)
        {
            cout << nom << " PROPOSER SANS_NOM\n";
            ++proposes;
            continue;
        }
        long long d = stoll(docS), b = stoll(secoursS);
        if (b <= d)
        {
            cout << nom << " EFFACER_SECOURS\n";
            ++effaces;
            continue;
        }
        long long avance = b - d;
        long long minutes = avance / 60;
        long long secondes = avance % 60;
        cout << nom << " PROPOSER " << minutes << ":" << (secondes < 10 ? "0" : "")
             << secondes << "\n";
        ++proposes;
    }

    cout << "PROPOSES " << proposes << "\n";
    cout << "EFFACES " << effaces << "\n";
    cout << "LECTURE_SEULE " << lectureSeule << "\n";
    return 0;
}
