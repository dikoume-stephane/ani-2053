#include "NkRefAutosave.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkref;

static int gEchecs = 0;
static void Verifier(int k, const char *quoi, bool ok)
{
    std::printf("%d. %s %s\n", k, quoi, ok ? "OK" : "ECHEC");
    if (!ok)
        ++gEchecs;
}

static void TickN(NkRefAutosave &a, float32 dt, int n)
{
    for (int i = 0; i < n; ++i)
        a.Tick(dt);
}

int main()
{
    // 1. sans modification, aucune sauvegarde en une heure
    {
        NkRefAutosave a(60.0f);
        bool jamais = true;
        for (int i = 0; i < 3600; ++i)
            if (a.Tick(1.0f))
                jamais = false;
        Verifier(1, "sans modification, aucune sauvegarde en une heure", jamais);
    }
    // 2. une modification n'est pas sauvée avant l'intervalle
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        bool jamais = true;
        for (int i = 0; i < 59; ++i)
            if (a.Tick(1.0f))
                jamais = false;
        Verifier(2, "une modification n'est pas sauvee avant l'intervalle", jamais);
    }
    // 3. elle l'est à l'intervalle
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        TickN(a, 1.0f, 59);
        Verifier(3, "elle est sauvee a l'intervalle", a.Tick(1.0f));
    }
    // 4. après une sauvegarde, plus rien sans modification
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        TickN(a, 1.0f, 60);
        a.Saved();
        bool jamais = true;
        for (int i = 0; i < 120; ++i)
            if (a.Tick(1.0f))
                jamais = false;
        Verifier(4, "apres une sauvegarde, plus rien sans modification", jamais);
    }
    // 5. après une longue attente, une modification est sauvée tout de suite
    {
        NkRefAutosave a(60.0f);
        TickN(a, 1.0f, 600);
        a.Touch();
        Verifier(5, "apres une longue attente, une modification est sauvee tout de suite", a.Tick(0.0f));
    }
    // 6. Saved() annule une sauvegarde en attente
    {
        NkRefAutosave a(10.0f);
        a.Touch();
        a.Saved();
        bool jamais = true;
        for (int i = 0; i < 100; ++i)
            if (a.Tick(1.0f))
                jamais = false;
        Verifier(6, "Saved() annule une sauvegarde en attente", jamais);
    }
    // 7-9. les trois tests du nom
    {
        NkString doc("D:/planches/personnages.nkref");
        NkString b = NkRefAutosave::BackupPath(doc);
        Verifier(7, "le secours n'est pas le document", b != doc);
        Verifier(8, "il commence par le chemin du document", b.StartsWith("D:/planches/personnages.nkref"));
        NkString vide;
        Verifier(9, "une planche sans nom a quand meme un secours", !NkRefAutosave::BackupPath(vide).Empty());
    }
    // 10. un temps négatif ne recule pas le temps écoulé
    {
        NkRefAutosave a(60.0f);
        a.Touch();
        TickN(a, 1.0f, 30);
        a.Tick(-100.0f);
        TickN(a, 1.0f, 28);
        bool avant = !a.Tick(1.0f);
        bool apres = a.Tick(1.0f);
        Verifier(10, "un temps negatif ne recule pas le temps ecoule", avant && apres);
    }

    if (gEchecs == 0)
        std::printf("TOUS LES TESTS PASSENT\n");
    return gEchecs == 0 ? 0 : 1;
}
