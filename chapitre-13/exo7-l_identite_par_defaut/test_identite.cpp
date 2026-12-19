#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include <cstdio>
#include <cmath>

using namespace nkentseu;
using namespace nkentseu::renderer;

// Projette un sommet (x, y) en pixel comme le dorsal logiciel.
static void Projeter(const float m[16], float vx, float vy, float vw, float vh,
                     float x, float y, float &px, float &py)
{
    float nx = m[0] * x + m[4] * y + m[12];
    float ny = m[1] * x + m[5] * y + m[13];
    px = vx + (nx + 1.0f) * 0.5f * vw;
    py = vy + (1.0f - ny) * 0.5f * vh;
}

// Mesure l'ecart max et le nombre de points exacts pour une vue et un viewport.
static void Mesurer(const NkView2D &v, int W, int H,
                    double &ecartMax, long long &exacts, long long &total)
{
    float m[16];
    v.ToProjectionMatrix(m);
    ecartMax = 0.0;
    exacts = 0;
    total = 0;
    for (int y = 0; y <= H; ++y)
    {
        for (int x = 0; x <= W; ++x)
        {
            float px, py;
            Projeter(m, 0, 0, (float)W, (float)H, (float)x, (float)y, px, py);
            double dx = std::fabs((double)px - (double)x);
            double dy = std::fabs((double)py - (double)y);
            double e = dx > dy ? dx : dy;
            if (e > ecartMax)
                ecartMax = e;
            if (e == 0.0)
                ++exacts;
            ++total;
        }
    }
}

int main()
{
    const int tailles[4][2] = {{800, 600}, {1280, 720}, {1920, 1080}, {333, 217}};
    bool tout = true;

    for (int i = 0; i < 4; ++i)
    {
        int W = tailles[i][0], H = tailles[i][1];
        NkView2D v;
        v.center = {(float)W / 2.0f, (float)H / 2.0f};
        v.size = {(float)W, (float)H};

        double ecartMax;
        long long exacts, total;
        Mesurer(v, W, H, ecartMax, exacts, total);
        bool ok = ecartMax < 0.001;
        if (!ok)
            tout = false;
        std::printf("identite %dx%d : ecart max %.9g pixel, %lld exacts sur %lld %s\n",
                    W, H, ecartMax, exacts, total, ok ? "OK" : "ECHEC");
    }

    // Temoin : vue zoomee x2 sur 800x600 (centre 400,300, taille 400x300)
    {
        NkView2D v;
        v.center = {400.0f, 300.0f};
        v.size = {400.0f, 300.0f};
        double ecartMax;
        long long exacts, total;
        Mesurer(v, 800, 600, ecartMax, exacts, total);
        bool ok = ecartMax > 1.0;
        if (!ok)
            tout = false;
        std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n",
                    ecartMax, ok ? "OK" : "ECHEC");
    }

    if (tout)
        std::printf("TOUS LES TESTS PASSENT\n");
    return tout ? 0 : 1;
}
