#pragma once

#include "NKContainers/String/NkString.h"

namespace nkref
{

    using namespace nkentseu;

    // Decides when the board should be saved automatically.
    // Pure: no window, no disk, no clock. The glue calls Tick with the elapsed time.
    //
    // Regles :
    //  1. On ne sauve que si la planche a change (Touch()).
    //  2. On ne sauve pas plus souvent que l'intervalle, compte depuis la derniere sauvegarde.
    //  3. On sauve a cote, jamais sur le document (BackupPath).
    class NkRefAutosave
    {
    public:
        explicit NkRefAutosave(float32 interval = 60.0f)
            : mInterval(interval) {}

        void Touch() { mDirty = true; }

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
