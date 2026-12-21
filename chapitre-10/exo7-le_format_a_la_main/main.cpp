#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Lecteur
{
    vector<unsigned char> b;
    size_t pos = 0;
    bool ok = true;

    bool octet(unsigned char &out)
    {
        if (pos >= b.size())
        {
            ok = false;
            return false;
        }
        out = b[pos++];
        return true;
    }
    bool u32(unsigned long &out)
    {
        if (pos + 4 > b.size())
        {
            ok = false;
            return false;
        }
        out = (unsigned long)b[pos] | ((unsigned long)b[pos + 1] << 8) |
              ((unsigned long)b[pos + 2] << 16) | ((unsigned long)b[pos + 3] << 24);
        pos += 4;
        return true;
    }
    bool f32(float &out)
    {
        if (pos + 4 > b.size())
        {
            ok = false;
            return false;
        }
        unsigned int v = (unsigned)b[pos] | ((unsigned)b[pos + 1] << 8) |
                         ((unsigned)b[pos + 2] << 16) | ((unsigned)b[pos + 3] << 24);
        memcpy(&out, &v, 4);
        pos += 4;
        return true;
    }
    bool sauter(unsigned long n)
    {
        if (pos + n > b.size())
        {
            ok = false;
            return false;
        }
        pos += n;
        return true;
    }
};

static string F2(double v)
{
    if (v > -0.005 && v < 0.005)
        v = 0.0;
    char buf[64];
    snprintf(buf, sizeof buf, "%.2f", v);
    return buf;
}

int main()
{
    long long T;
    if (!(cin >> T))
        return 0;
    vector<unsigned char> octets;
    string tok;
    while ((long long)octets.size() < T && cin >> tok)
    {
        octets.push_back((unsigned char)stoul(tok, nullptr, 16));
    }
    Lecteur r;
    r.b = octets;

    unsigned char m0, m1, m2, m3;
    if (!r.octet(m0) || !r.octet(m1) || !r.octet(m2) || !r.octet(m3))
    {
        cout << "TRONQUE\n";
        return 0;
    }
    if (!(m0 == 0x4E && m1 == 0x4B && m2 == 0x52 && m3 == 0x46))
    {
        cout << "PAS_UNE_PLANCHE\n";
        return 0;
    }
    unsigned long version;
    if (!r.u32(version))
    {
        cout << "TRONQUE\n";
        return 0;
    }
    if (version != 1)
    {
        cout << "VERSION_INCONNUE " << version << "\n";
        return 0;
    }

    float fcx, fcy, fzoom;
    if (!r.f32(fcx) || !r.f32(fcy) || !r.f32(fzoom))
    {
        cout << "TRONQUE\n";
        return 0;
    }
    unsigned char theme, grille, p1, p2;
    if (!r.octet(theme) || !r.octet(grille) || !r.octet(p1) || !r.octet(p2))
    {
        cout << "TRONQUE\n";
        return 0;
    }
    unsigned long images;
    if (!r.u32(images))
    {
        cout << "TRONQUE\n";
        return 0;
    }

    struct Img
    {
        float x, y, e, rot, exp;
        int mx, my;
        unsigned long w, h, t;
    };
    vector<Img> imgs;
    for (unsigned long i = 0; i < images; ++i)
    {
        Img im{};
        unsigned char a, b, i1, i2;
        if (!r.f32(im.x) || !r.f32(im.y) || !r.f32(im.e) || !r.f32(im.rot) || !r.f32(im.exp))
        {
            cout << "TRONQUE\n";
            return 0;
        }
        if (!r.octet(a) || !r.octet(b) || !r.octet(i1) || !r.octet(i2))
        {
            cout << "TRONQUE\n";
            return 0;
        }
        im.mx = a ? 1 : 0;
        im.my = b ? 1 : 0;
        if (!r.u32(im.w) || !r.u32(im.h) || !r.u32(im.t))
        {
            cout << "TRONQUE\n";
            return 0;
        }
        if (!r.sauter(im.t))
        {
            cout << "TRONQUE\n";
            return 0;
        }
        imgs.push_back(im);
    }
    unsigned long traits;
    if (!r.u32(traits))
    {
        cout << "TRONQUE\n";
        return 0;
    }
    struct Trait
    {
        int r, g, b, a;
        float ep;
        vector<pair<float, float>> pts;
    };
    vector<Trait> trs;
    for (unsigned long i = 0; i < traits; ++i)
    {
        Trait tr{};
        unsigned char cr, cg, cb, ca;
        unsigned long np;
        if (!r.octet(cr) || !r.octet(cg) || !r.octet(cb) || !r.octet(ca))
        {
            cout << "TRONQUE\n";
            return 0;
        }
        if (!r.f32(tr.ep))
        {
            cout << "TRONQUE\n";
            return 0;
        }
        if (!r.u32(np))
        {
            cout << "TRONQUE\n";
            return 0;
        }
        tr.r = cr;
        tr.g = cg;
        tr.b = cb;
        tr.a = ca;
        for (unsigned long k = 0; k < np; ++k)
        {
            float px, py;
            if (!r.f32(px) || !r.f32(py))
            {
                cout << "TRONQUE\n";
                return 0;
            }
            tr.pts.push_back({px, py});
        }
        trs.push_back(tr);
    }

    cout << "VUE " << F2(fcx) << " " << F2(fcy) << " " << F2(fzoom) << "\n";
    cout << "THEME " << (theme != 0 ? "SOMBRE" : "CLAIR") << "\n";
    cout << "GRILLE " << (grille == 0 ? "AFFICHEE" : "CACHEE") << "\n";
    cout << "IMAGES " << imgs.size() << "\n";
    for (size_t k = 0; k < imgs.size(); ++k)
    {
        const Img &im = imgs[k];
        cout << "IMAGE " << k + 1 << " " << F2(im.x) << " " << F2(im.y) << " " << F2(im.e) << " "
             << F2(im.rot) << " " << F2(im.exp) << " " << im.mx << " " << im.my << " "
             << im.w << " " << im.h << " " << im.t << "\n";
    }
    cout << "TRAITS " << trs.size() << "\n";
    for (size_t k = 0; k < trs.size(); ++k)
    {
        const Trait &tr = trs[k];
        cout << "TRAIT " << k + 1 << " " << tr.r << " " << tr.g << " " << tr.b << " " << tr.a
             << " " << F2(tr.ep) << " " << tr.pts.size() << "\n";
        for (const auto &pt : tr.pts)
            cout << "POINT " << F2(pt.first) << " " << F2(pt.second) << "\n";
    }
    return 0;
}
