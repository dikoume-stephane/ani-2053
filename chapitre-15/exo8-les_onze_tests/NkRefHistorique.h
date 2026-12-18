#pragma once

#include "NkRef/NkRefBoard.h"

// Historique d'annulation par instantanes contre le vrai modele NkRefBoard.
// Il ne connait ni texture, ni fenetre, ni fichier : un instantane est une
// copie de items et de active (NkVector se copie en profondeur).
class NkRefHistorique
{
public:
    struct Instantane
    {
        nkentseu::NkVector<nkref::NkRefItem> items;
        nkentseu::int32 active;
    };

    explicit NkRefHistorique(nkentseu::uint32 profondeurMax = 50)
        : mProfondeur(profondeurMax) {}

    // A appeler avant de modifier la planche. g est le numero du geste :
    // deux Avant d'un meme geste non nul n'empilent qu'un instantane.
    void Avant(const nkref::NkRefBoard &planche, long long geste)
    {
        if (geste != 0 && geste == mDernierGeste && !mPasse.Empty())
            return;
        mDernierGeste = geste;
        mPasse.PushBack(Copier(planche));
        mFutur.Clear();
        while (mPasse.Size() > (nkentseu::usize)mProfondeur)
            mPasse.RemoveAt(0);
    }

    // Le geste en cours se termine : le prochain Avant, meme avec le meme
    // numero, empilera un instantane nouveau.
    void FinDuGeste() { mDernierGeste = 0; }

    bool PeutAnnuler() const { return !mPasse.Empty(); }
    bool PeutRefaire() const { return !mFutur.Empty(); }

    bool Annuler(nkref::NkRefBoard &planche)
    {
        if (mPasse.Empty())
            return false;
        mFutur.PushBack(Copier(planche));
        Restaurer(planche, mPasse[mPasse.Size() - 1]);
        mPasse.PopBack();
        mDernierGeste = 0;
        return true;
    }

    bool Refaire(nkref::NkRefBoard &planche)
    {
        if (mFutur.Empty())
            return false;
        mPasse.PushBack(Copier(planche));
        Restaurer(planche, mFutur[mFutur.Size() - 1]);
        mFutur.PopBack();
        mDernierGeste = 0;
        return true;
    }

    void Vider()
    {
        mPasse.Clear();
        mFutur.Clear();
        mDernierGeste = 0;
    }

private:
    static Instantane Copier(const nkref::NkRefBoard &planche)
    {
        Instantane s;
        s.items = planche.items;
        s.active = planche.active;
        return s;
    }

    static void Restaurer(nkref::NkRefBoard &planche, const Instantane &s)
    {
        planche.items = s.items;
        planche.active = s.active;
    }

    nkentseu::uint32 mProfondeur;
    long long mDernierGeste = 0;
    nkentseu::NkVector<Instantane> mPasse;
    nkentseu::NkVector<Instantane> mFutur;
};
