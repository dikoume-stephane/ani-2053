#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Drop
{
    long long n;
    string chemin;
    long long px, py;
};
struct Clic
{
    long long n;
    long long px, py;
};
struct Action3
{
    long long n, a, b;
}; // PAN (dx,dy), MOVE (dx,dy), ZOOM (f,px,py) traite a part
struct Zoom
{
    long long n, f, px, py;
};
struct Simple
{
    long long n;
    long long v;
}; // PACK (v=0), GRID (v), EXIT

static vector<string> Split(const string &s, char sep)
{
    vector<string> out;
    string cur;
    for (char c : s)
    {
        if (c == sep)
        {
            out.push_back(cur);
            cur.clear();
        }
        else
            cur += c;
    }
    out.push_back(cur);
    return out;
}

static bool toLong(const string &s, long long &out)
{
    if (s.empty())
        return false;
    try
    {
        size_t pos = 0;
        out = stoll(s, &pos);
        return pos == s.size();
    }
    catch (...)
    {
        return false;
    }
}

int main()
{
    vector<Zoom> zooms;
    vector<Action3> pans;
    vector<Drop> drops;
    vector<Clic> clics;
    vector<Action3> moves;
    vector<Simple> packs;
    vector<Simple> grids;
    vector<long long> shots;
    bool aExit = false;
    long long exitN = 0;
    long long ignores = 0;

    string ligne;
    while (getline(cin, ligne))
    {
        if (ligne.empty())
            continue;
        size_t eq = ligne.find('=');
        if (eq == string::npos)
            continue;
        string nom = ligne.substr(0, eq);
        string val = ligne.substr(eq + 1);

        if (nom == "NK_AGENT_EXIT")
        {
            long long n;
            if (toLong(val, n))
            {
                aExit = true;
                exitN = n;
            }
            else
                ++ignores;
        }
        else if (nom == "NK_AGENT_SHOT")
        {
            auto elems = Split(val, ',');
            int gardes = 0;
            for (const string &e : elems)
            {
                if (gardes >= 8)
                {
                    ++ignores;
                    continue;
                }
                long long n;
                if (toLong(e, n))
                {
                    shots.push_back(n);
                    ++gardes;
                }
                else
                    ++ignores;
            }
        }
        else if (nom == "NK_AGENT_PACK")
        {
            long long n;
            if (toLong(val, n))
                packs.push_back({n, 0});
            else
                ++ignores;
        }
        else if (nom == "NK_AGENT_PAN" || nom == "NK_AGENT_MOVE")
        {
            auto ch = Split(val, ':');
            if (ch.size() < 3)
            {
                ++ignores;
                continue;
            }
            long long n, a, b;
            if (!toLong(ch[0], n) || !toLong(ch[1], a) || !toLong(ch[2], b))
            {
                ++ignores;
                continue;
            }
            (nom == "NK_AGENT_PAN" ? pans : moves).push_back({n, a, b});
        }
        else if (nom == "NK_AGENT_ZOOM")
        {
            auto ch = Split(val, ':');
            if (ch.size() < 4)
            {
                ++ignores;
                continue;
            }
            long long n, f, px, py;
            if (!toLong(ch[0], n) || !toLong(ch[1], f) || !toLong(ch[2], px) || !toLong(ch[3], py))
            {
                ++ignores;
                continue;
            }
            zooms.push_back({n, f, px, py});
        }
        else if (nom == "NK_AGENT_GRID")
        {
            auto ch = Split(val, ':');
            if (ch.size() < 2)
            {
                ++ignores;
                continue;
            }
            long long n, v;
            if (!toLong(ch[0], n) || !toLong(ch[1], v))
            {
                ++ignores;
                continue;
            }
            grids.push_back({n, v});
        }
        else if (nom == "NK_AGENT_CLICK")
        {
            auto elems = Split(val, ';');
            int gardes = 0;
            for (const string &e : elems)
            {
                if (gardes >= 8)
                {
                    ++ignores;
                    continue;
                }
                auto ch = Split(e, ':');
                if (ch.size() < 3)
                {
                    ++ignores;
                    continue;
                }
                long long n, px, py;
                if (!toLong(ch[0], n) || !toLong(ch[1], px) || !toLong(ch[2], py))
                {
                    ++ignores;
                    continue;
                }
                clics.push_back({n, px, py});
                ++gardes;
            }
        }
        else if (nom == "NK_AGENT_DROP")
        {
            auto elems = Split(val, ';');
            int gardes = 0;
            for (const string &e : elems)
            {
                if (gardes >= 8)
                {
                    ++ignores;
                    continue;
                }
                size_t p1 = e.find(':');
                size_t p2 = (p1 == string::npos) ? string::npos : e.find(':', p1 + 1);
                size_t p3 = (p2 == string::npos) ? string::npos : e.find(':', p2 + 1);
                if (p3 == string::npos)
                {
                    ++ignores;
                    continue;
                }
                long long n, px, py;
                if (!toLong(e.substr(0, p1), n) || !toLong(e.substr(p1 + 1, p2 - p1 - 1), px) || !toLong(e.substr(p2 + 1, p3 - p2 - 1), py))
                {
                    ++ignores;
                    continue;
                }
                drops.push_back({n, e.substr(p3 + 1), px, py});
                ++gardes;
            }
        }
    }

    // Compteur d'actions gardees qui ont lieu (toute action avec n > 0 finit par avoir lieu,
    // sauf si la sortie l'empeche).
    int liees = 0;
    long long arret = -1;
    bool aArret = aExit && exitN > 0;
    // La sortie a EXIT: la boucle joue les tours t=0.. et s'arrete quand t+1 atteint exitN,
    // donc dernier tour joue = exitN - 1.
    long long dernierTour = aArret ? exitN - 1 : -1;
    if (aArret && dernierTour < 0)
        aArret = false;

    long long t = 0;
    while (true)
    {
        for (const auto &a : pans)
            if (a.n == t)
            {
                cout << "TOUR " << t << " PAN " << a.a << " " << a.b << "\n";
                ++liees;
            }
        for (const auto &a : zooms)
            if (a.n == t)
            {
                cout << "TOUR " << t << " ZOOM " << a.f << " " << a.px << " " << a.py << "\n";
                ++liees;
            }
        for (const auto &a : drops)
            if (a.n == t)
            {
                cout << "TOUR " << t << " DEPOT " << a.chemin << " " << a.px << " " << a.py << "\n";
                ++liees;
            }
        for (const auto &a : clics)
            if (a.n == t)
            {
                cout << "TOUR " << t << " CLIC " << a.px << " " << a.py << "\n";
                ++liees;
            }
        for (const auto &a : moves)
            if (a.n == t)
            {
                cout << "TOUR " << t << " MOVE " << a.a << " " << a.b << "\n";
                ++liees;
            }
        for (const auto &a : packs)
            if (a.n == t)
            {
                cout << "TOUR " << t << " RANGE\n";
                ++liees;
            }
        for (const auto &a : grids)
            if (a.n == t)
            {
                cout << "TOUR " << t << " GRILLE " << a.v << "\n";
                ++liees;
            }

        ++t; // le compteur passe a t + 1
        for (long long s : shots)
            if (s == t)
            {
                cout << "TOUR " << (t - 1) << " CAPTURE\n";
                ++liees;
            }

        if (aArret && t >= exitN)
        {
            arret = t - 1;
            break;
        }
        if (!aArret)
        {
            // sans arret : on s'arrete quand plus rien ne peut avoir lieu
            long long maxN = 0;
            for (const auto &a : pans)
                if (a.n > 0 && a.n > maxN)
                    maxN = a.n;
            for (const auto &a : zooms)
                if (a.n > 0 && a.n > maxN)
                    maxN = a.n;
            for (const auto &a : drops)
                if (a.n > 0 && a.n > maxN)
                    maxN = a.n;
            for (const auto &a : clics)
                if (a.n > 0 && a.n > maxN)
                    maxN = a.n;
            for (const auto &a : moves)
                if (a.n > 0 && a.n > maxN)
                    maxN = a.n;
            for (const auto &a : packs)
                if (a.n > 0 && a.n > maxN)
                    maxN = a.n;
            for (const auto &a : grids)
                if (a.n > 0 && a.n > maxN)
                    maxN = a.n;
            for (long long s : shots)
                if (s > 0 && s > maxN)
                    maxN = s;
            if (t > maxN)
                break;
        }
    }

    long long totalActions = (long long)(pans.size() + zooms.size() + drops.size() + clics.size() + moves.size() + packs.size() + grids.size() + shots.size());
    long long jamais = totalActions - liees;

    if (aArret)
        cout << "ARRET " << arret << "\n";
    else
        cout << "SANS_ARRET\n";
    cout << "JAMAIS " << jamais << "\n";
    cout << "IGNORES " << ignores << "\n";
    return 0;
}

