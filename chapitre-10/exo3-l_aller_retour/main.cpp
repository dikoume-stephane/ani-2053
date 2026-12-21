#include <cstdio>
#include <iostream>
#include <string>

using namespace std;

static double cx = 0.0, cy = 0.0, zoom = 1.0;
static double W = 0.0, H = 0.0;

static void Arrondi2(double v, char *buf, size_t n)
{
    if (v > -0.005 && v < 0.005)
        v = 0.0; // evite -0.00
    snprintf(buf, n, "%.2f", v);
}

int main()
{
    cin >> W >> H;

    string cmd;
    while (cin >> cmd)
    {
        char bx[64], by[64];
        if (cmd == "VERS_MONDE")
        {
            double px, py;
            cin >> px >> py;
            double x = cx + (px - W / 2.0) / zoom;
            double y = cy + (py - H / 2.0) / zoom;
            Arrondi2(x, bx, sizeof bx);
            Arrondi2(y, by, sizeof by);
            cout << "MONDE " << bx << " " << by << "\n";
        }
        else if (cmd == "VERS_PIXEL")
        {
            double mx, my;
            cin >> mx >> my;
            double x = (mx - cx) * zoom + W / 2.0;
            double y = (my - cy) * zoom + H / 2.0;
            Arrondi2(x, bx, sizeof bx);
            Arrondi2(y, by, sizeof by);
            cout << "PIXEL " << bx << " " << by << "\n";
        }
        else if (cmd == "DEPLACE")
        {
            double dx, dy;
            cin >> dx >> dy;
            cx -= dx / zoom;
            cy -= dy / zoom;
        }
        else if (cmd == "ZOOM")
        {
            double f, px, py;
            cin >> f >> px >> py;
            double ax = cx + (px - W / 2.0) / zoom;
            double ay = cy + (py - H / 2.0) / zoom;
            zoom *= f;
            if (zoom < 0.02)
                zoom = 0.02;
            if (zoom > 64.0)
                zoom = 64.0;
            cx = ax - (px - W / 2.0) / zoom;
            cy = ay - (py - H / 2.0) / zoom;
        }
        else if (cmd == "GRILLE")
        {
            double m;
            cin >> m;
            double s = 1.0;
            while (s * zoom < m)
                s *= 2.0;
            while (s * 0.5 * zoom >= m)
                s *= 0.5;
            printf("GRILLE %.6f\n", s);
        }
        else if (cmd == "ORIGINE")
        {
            cx = 0.0;
            cy = 0.0;
            zoom = 1.0;
        }
    }

    char bx[64], by[64], bz[64];
    Arrondi2(cx, bx, sizeof bx);
    Arrondi2(cy, by, sizeof by);
    Arrondi2(zoom, bz, sizeof bz);
    cout << "CENTRE " << bx << " " << by << "\n";
    cout << "ZOOM " << bz << "\n";
    return 0;
}
