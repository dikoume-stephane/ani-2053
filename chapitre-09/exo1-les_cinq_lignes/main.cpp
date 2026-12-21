#include <iostream>
#include <string>

using namespace std;

static string SansEspaces(const string &s)
{
    string out;
    for (char c : s)
        if (c != ' ' && c != '\t' && c != '\r')
            out += c;
    return out;
}

int main()
{
    string C;
    getline(cin, C);
    C = SansEspaces(C);

    // Etats : 0 ABSENT, 1 ECRIT, 2 DEFAUT, 3 SUPPRIME
    string etat[5] = {"ABSENT", "ABSENT", "ABSENT", "ABSENT", "ABSENT"};
    const char *noms[5] = {"DESTRUCTEUR", "COPIE", "AFFECTATION_COPIE", "DEPLACEMENT", "AFFECTATION_DEPLACEMENT"};

    auto etatDe = [](const string &l) -> int
    {
        if (l.size() >= 8 && l.compare(l.size() - 8, 8, "=delete;") == 0)
            return 3;
        if (l.size() >= 9 && l.compare(l.size() - 9, 9, "=default;") == 0)
            return 2;
        return 1;
    };

    string ligne;
    while (getline(cin, ligne))
    {
        size_t c = ligne.find("//");
        if (c != string::npos)
            ligne = ligne.substr(0, c);
        string l = SansEspaces(ligne);
        if (l.empty())
            continue;

        int membre = -1;
        if (l.find("~" + C + "(") != string::npos)
            membre = 0;
        else if (l.find(C + "(const" + C + "&") == 0)
        {
            // second & juste apres ?
            size_t p = C.size() + 1 + 5 + C.size() + 1; // position apres C(constC&
            bool second = (p < l.size() && l[p] == '&');
            if (!second)
                membre = 1;
        }
        else if (l.find(C + "&operator=(const" + C + "&") == 0)
        {
            size_t p = C.size() + 1 + 9 + 1 + 5 + C.size() + 1;
            bool second = (p < l.size() && l[p] == '&');
            if (!second)
                membre = 2;
        }
        else if (l.find(C + "(" + C + "&&") == 0)
            membre = 3;
        else if (l.find(C + "&operator=(" + C + "&&") == 0)
            membre = 4;

        if (membre < 0)
            continue;
        int e = etatDe(l);
        etat[membre] = (e == 3 ? "SUPPRIME" : (e == 2 ? "DEFAUT" : "ECRIT"));
    }

    bool declare[5];
    for (int i = 0; i < 5; ++i)
        declare[i] = (etat[i] != "ABSENT");

    string regle;
    int nb = 0;
    for (int i = 0; i < 5; ++i)
        if (declare[i])
            ++nb;
    if (nb == 0)
        regle = "ZERO";
    else if (nb == 5)
        regle = "CINQ";
    else if (declare[0] && declare[1] && declare[2] && !declare[3] && !declare[4])
        regle = "TROIS";
    else
        regle = "INCOMPLETE";

    for (int i = 0; i < 5; ++i)
        cout << noms[i] << " " << etat[i] << "\n";
    cout << "REGLE " << regle << "\n";
    if (regle == "INCOMPLETE")
    {
        bool deplacement = declare[3] || declare[4];
        for (int i = 0; i < 5; ++i)
        {
            if (declare[i])
                continue;
            if (!deplacement && i >= 3)
                continue;
            cout << "MANQUE " << noms[i] << "\n";
        }
    }
    cout << "POSSEDE " << (etat[0] == "ECRIT" ? "OUI" : "NON") << "\n";
    cout << "UNIQUE " << ((etat[1] == "SUPPRIME" && (etat[3] == "ECRIT" || etat[3] == "DEFAUT")) ? "OUI" : "NON") << "\n";
    return 0;
}
