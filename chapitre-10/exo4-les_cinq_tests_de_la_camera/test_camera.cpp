#include "NkRef/NkRefView.h"
#include <cmath>
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::math;
using namespace nkref;

static bool Proche(float32 a, float32 b, float32 eps = 0.001f)
{
    return std::fabs(a - b) <= eps;
}

static bool aller_retour()
{
    NkRefView v;
    v.center = {123.0f, -45.0f};
    v.zoom = 2.5f;
    NkVec2f vp{800.0f, 600.0f};
    NkVec2f p{317.0f, 128.0f};
    NkVec2f w = v.PixelToWorld(p, vp);
    NkVec2f back = v.WorldToPixel(w, vp);
    return Proche(back.x, p.x) && Proche(back.y, p.y);
}

static bool point_fixe()
{
    NkRefView v;
    v.center = {10.0f, 20.0f};
    v.zoom = 1.0f;
    NkVec2f vp{800.0f, 600.0f};
    NkVec2f p{250.0f, 400.0f};
    NkVec2f avant = v.PixelToWorld(p, vp);
    v.ZoomAtPixel(3.0f, p, vp);
    NkVec2f apres = v.PixelToWorld(p, vp);
    return Proche(avant.x, apres.x) && Proche(avant.y, apres.y);
}

static bool bornes()
{
    NkRefView v;
    NkVec2f vp{800.0f, 600.0f};
    v.ZoomAtPixel(1000.0f, {400.0f, 300.0f}, vp);
    if (v.zoom != NkRefView::kZoomMax)
        return false;
    v.ZoomAtPixel(0.00001f, {400.0f, 300.0f}, vp);
    if (v.zoom != NkRefView::kZoomMin)
        return false;
    return true;
}

static bool grille()
{
    NkRefView v;
    v.zoom = 64.0f;
    float32 precedent = v.GridSpacing(32.0f);
    for (int i = 0; i < 20; ++i)
    {
        v.zoom *= 0.5f;
        float32 s = v.GridSpacing(32.0f);
        if (s < precedent - 1e-6f)
            return false; // le pas ne doit jamais diminuer
        precedent = s;
    }
    return true;
}

static bool origine()
{
    NkRefView v;
    NkVec2f vp{800.0f, 600.0f};
    v.ZoomAtPixel(2.0f, {100.0f, 50.0f}, vp);
    v.PanByPixels(40.0f, -20.0f);
    v.Reset();
    return v.center.x == 0.0f && v.center.y == 0.0f && v.zoom == 1.0f;
}

int main()
{
    struct T
    {
        const char *nom;
        bool (*f)();
    };
    T tests[5] = {
        {"aller_retour", aller_retour},
        {"point_fixe", point_fixe},
        {"bornes", bornes},
        {"grille", grille},
        {"origine", origine},
    };
    bool tous = true;
    for (const T &t : tests)
    {
        bool ok = t.f();
        if (!ok)
            tous = false;
        std::printf("TEST %s : %s\n", t.nom, ok ? "OK" : "ECHEC");
    }
    return tous ? 0 : 1;
}
