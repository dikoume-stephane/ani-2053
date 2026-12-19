#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkref;

template <class T>
static bool Distingue()
{
    T c(60.0f);
    for (int i = 0; i < 600; ++i)
        c.Tick(1.0f);
    c.Touch();
    return c.Tick(1.0f);
}

int main()
{
    bool okSave = Distingue<NkRefAutosave>();
    bool okModif = Distingue<NkRefAutosaveModif>();
    // Le test qui distingue doit rendre vrai pour la semantique « depuis la
    // sauvegarde » et faux pour « depuis la modification ».
    std::printf("distingue : sauvegarde %s, modification %s\n",
                okSave ? "OK" : "ECHEC", okModif ? "OK" : "ECHEC");

    // Scenario « l'artiste part dejeuner » : I = 60, 3600 Tick(1.0f) numerotes
    // de 1 a 3600, Touch() juste avant l'appel 150, l'artiste part apres 170.
    {
        NkRefAutosave c(60.0f);
        int secours = 0;
        for (int i = 1; i <= 3600; ++i)
        {
            if (i == 150)
                c.Touch();
            if (c.Tick(1.0f))
            {
                secours = i;
                c.Saved();
                break;
            }
        }
        std::printf("depuis la sauvegarde : touche 150, secours %d, fenetre %d, avant le depart : %s\n",
                    secours, secours - 150, (secours <= 170) ? "oui" : "non");
    }
    {
        NkRefAutosaveModif c(60.0f);
        int secours = 0;
        for (int i = 1; i <= 3600; ++i)
        {
            if (i == 150)
                c.Touch();
            if (c.Tick(1.0f))
            {
                secours = i;
                c.Saved();
                break;
            }
        }
        std::printf("depuis la modification : touche 150, secours %d, fenetre %d, avant le depart : %s\n",
                    secours, secours - 150, (secours <= 170) ? "oui" : "non");
    }
    return 0;
}
