#include "NkRefHistorique.h"

#include <cstdio>

using namespace nkentseu;
using nkref::NkRefBoard;
using nkref::NkRefItem;

// Compte les tests passes et affiche OK ou ECHEC.
static int gEchecs = 0;

static void Verifier(int numero, bool condition, const char *nom)
{
    if (condition)
    {
        std::printf("%d OK\n", numero);
    }
    else
    {
        std::printf("%d ECHEC\n", numero);
        ++gEchecs;
    }
    (void)nom;
}

static NkRefBoard PlancheAvec2Items()
{
    NkRefBoard b;
    b.AddItem(math::NkVec2f{10.0f, 10.0f}, 100, 100, NkString());
    b.AddItem(math::NkVec2f{50.0f, 50.0f}, 100, 100, NkString());
    return b;
}

int main()
{
    // 1. Rien a annuler au depart.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        Verifier(1, !h.PeutAnnuler() && !h.PeutRefaire(), "vide");
    }

    // 2. Une suppression s'annule : les deux items reviennent.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        NkVector<int32> removed;
        b.Select(0, false);
        h.Avant(b, 1);
        b.RemoveSelected(removed);
        Verifier(2, b.items.Size() == 1, "suppression");
    }

    // 3. Son annulation rend l'etat d'avant : deux items et l'actif.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        NkVector<int32> removed;
        b.Select(0, false);
        h.Avant(b, 1);
        b.RemoveSelected(removed);
        h.Annuler(b);
        Verifier(3, b.items.Size() == 2 && b.active == 0, "annulation");
    }

    // 4. Refaire rejoue la suppression.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        NkVector<int32> removed;
        b.Select(0, false);
        h.Avant(b, 1);
        b.RemoveSelected(removed);
        h.Annuler(b);
        h.Refaire(b);
        Verifier(4, b.items.Size() == 1, "refaire");
    }

    // 5. Un futur existe apres une annulation.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        NkVector<int32> removed;
        b.Select(0, false);
        h.Avant(b, 1);
        b.RemoveSelected(removed);
        h.Annuler(b);
        Verifier(5, h.PeutRefaire() && !h.PeutAnnuler(), "futur");
    }

    // 6. Une action nouvelle efface le futur.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        NkVector<int32> removed;
        b.Select(0, false);
        h.Avant(b, 1);
        b.RemoveSelected(removed);
        h.Annuler(b);
        h.Avant(b, 2);
        b.Select(1, false);
        b.RemoveSelected(removed);
        Verifier(6, !h.PeutRefaire(), "efface_futur");
    }

    // 7. Un glisser de cent pas tient en une seule annulation.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        b.Select(0, false);
        for (int p = 0; p < 100; ++p)
        {
            h.Avant(b, 7);
            b.MoveSelected(math::NkVec2f{1.0f, 0.0f});
        }
        h.FinDuGeste();
        h.Annuler(b);
        Verifier(7, b.items[0].pos.x == 10.0f, "glisser");
    }

    // 8. Apres l'annulation du glisser, la position de depart est rendue.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        b.Select(0, false);
        for (int p = 0; p < 100; ++p)
        {
            h.Avant(b, 7);
            b.MoveSelected(math::NkVec2f{1.0f, 0.0f});
        }
        h.FinDuGeste();
        h.Annuler(b);
        Verifier(8, b.items[0].pos.x == 10.0f && b.items[0].pos.y == 10.0f, "depart");
    }

    // 9. Deux gestes demandent deux annulations.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        b.Select(0, false);
        h.Avant(b, 1);
        b.MoveSelected(math::NkVec2f{5.0f, 0.0f});
        h.FinDuGeste();
        h.Avant(b, 2);
        b.MoveSelected(math::NkVec2f{5.0f, 0.0f});
        h.FinDuGeste();
        h.Annuler(b);
        bool apresUne = b.items[0].pos.x == 15.0f;
        h.Annuler(b);
        bool apresDeux = b.items[0].pos.x == 10.0f;
        Verifier(9, apresUne && apresDeux, "deux_gestes");
    }

    // 10. La pile est bornee : au-dela de profondeur, on oublie le plus vieux.
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h(3);
        b.Select(0, false);
        for (int g = 1; g <= 5; ++g)
        {
            h.Avant(b, g);
            b.MoveSelected(math::NkVec2f{1.0f, 0.0f});
            h.FinDuGeste();
        }
        int annulations = 0;
        while (h.Annuler(b))
            ++annulations;
        Verifier(10, annulations == 3 && b.items[0].pos.x == 12.0f, "bornee");
    }

    // 11. Annuler puis refaire redonne exactement l'etat (items et actif).
    {
        NkRefBoard b = PlancheAvec2Items();
        NkRefHistorique h;
        NkVector<int32> removed;
        b.Select(1, false);
        h.Avant(b, 1);
        b.RemoveSelected(removed);
        NkRefBoard avant = b;
        h.Annuler(b);
        bool annuleOk = b.items.Size() == 2 && b.active == 1;
        h.Refaire(b);
        bool refaitOk = b.items.Size() == avant.items.Size() &&
                        b.active == avant.active &&
                        b.items[0].id == avant.items[0].id &&
                        b.items[0].pos.x == avant.items[0].pos.x;
        Verifier(11, annuleOk && refaitOk, "aller_retour");
    }

    if (gEchecs == 0)
        std::printf("TOUS LES TESTS PASSENT\n");
    return gEchecs == 0 ? 0 : 1;
}
