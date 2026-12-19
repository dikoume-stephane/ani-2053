#pragma once

#include "NKContainers/String/NkString.h"

namespace nkref
{

    using namespace nkentseu;

    // Copie de NkRefAutosave.h avec l'autre semantique :
    // l'intervalle se compte depuis la derniere modification.
    // Seule Touch() change : elle remet aussi le temps ecoule a zero.
    class NkRefAutosaveModif
    {
    public:
        explicit NkRefAutosaveModif(float32 interval = 60.0f)
            : mInterval(interval) {}

        void Touch()
        {
            mDirty = true;
            mElapsed = 0.0f;
        }

        bool Tick(float32 dt)
        {
            if (dt > 0.0f)
                mElapsed += dt;
            return mDirty && mElapsed >= mInterval;
        }

        void Saved()
        {
            mDirty = false;
            mElapsed = 0.0f;
        }

        static NkString BackupPath(const NkString &document)
        {
            if (document.Empty())
                return NkString("planche-sans-nom.nkref.auto");
            return document + NkString(".auto");
        }

    private:
        float32 mInterval;
        float32 mElapsed = 0.0f;
        bool mDirty = false;
    };

} // namespace nkref
