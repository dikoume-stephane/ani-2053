#include "Dames/NkDamesRegles.h"
#include <cstdio>
using namespace nkentseu;
using namespace nkentseu::jeux;

struct Partie { int coups = 0, blancs = 0, noirs = 0; NkDamesCamp gagnant = NkDamesCamp::NK_BLANC; bool ok = false; };

static Partie Jouer() {
    Partie r; NkDamesPartie p; NkVector<NkDamesCoup> coups; bool refus = false;
    while (!p.EstTerminee(r.gagnant) && r.coups < 1000) {
        coups.Clear(); p.CoupsLegaux(coups);
        if (coups.Size() == 0) break;
        if (!p.Jouer(coups[0])) { refus = true; break; }
        ++r.coups;
    }
    bool finie = p.EstTerminee(r.gagnant);
    r.blancs = p.CompterPieces(NkDamesCamp::NK_BLANC);
    r.noirs = p.CompterPieces(NkDamesCamp::NK_NOIR);
    coups.Clear(); p.CoupsLegaux(coups);
    NkDamesCamp autre = r.gagnant == NkDamesCamp::NK_BLANC ? NkDamesCamp::NK_NOIR : NkDamesCamp::NK_BLANC;
    r.ok = !refus && finie && coups.Size() == 0 && p.Trait() == autre;
    return r;
}

int main() {
    Partie a = Jouer(), b = Jouer();
    std::printf("partie : %d coups, blancs %d pieces, noirs %d pieces, gagnant %s %s\n",
                a.coups, a.blancs, a.noirs, a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR", a.ok ? "OK" : "ECHEC");
    bool identique = a.ok && b.ok && a.coups == b.coups && a.blancs == b.blancs && a.noirs == b.noirs && a.gagnant == b.gagnant;
    std::printf("rejouee : %s\n", identique ? "identique OK" : "differente ECHEC");
    if (a.ok && identique) std::printf("TOUS LES TESTS PASSENT\n");
    return (a.ok && identique) ? 0 : 1;
}
