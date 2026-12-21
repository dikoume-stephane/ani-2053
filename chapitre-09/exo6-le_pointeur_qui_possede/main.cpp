#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

int main()
{
    int N;
    cin >> N;
    struct Op
    {
        string cmd, a, b;
    };
    vector<Op> ops(N);
    bool aCopie = false;
    for (int i = 0; i < N; ++i)
    {
        cin >> ops[i].cmd;
        if (ops[i].cmd == "NEW" || ops[i].cmd == "RESET" || ops[i].cmd == "USE")
            cin >> ops[i].a;
        else if (ops[i].cmd == "MOVE" || ops[i].cmd == "COPY")
            cin >> ops[i].a >> ops[i].b;
        if (ops[i].cmd == "COPY")
            aCopie = true;
    }

    if (aCopie)
    {
        for (int i = 0; i < N; ++i)
            if (ops[i].cmd == "COPY")
                cout << "REFUSE " << i + 1 << "\n";
        return 0;
    }

    map<string, int> detenu; // variable -> id objet (0 = nul)
    vector<string> apparition;
    map<string, bool> vu;
    int prochain = 1;
    long long crees = 0, detruits = 0, nuls = 0;

    auto tuer = [&](int id)
    {
        if (id > 0)
        {
            cout << "DETRUIT " << id << "\n";
            ++detruits;
        }
    };
    auto voir = [&](const string &v)
    {
        if (!vu[v])
        {
            vu[v] = true;
            apparition.push_back(v);
        }
        if (!detenu.count(v))
            detenu[v] = 0;
    };

    for (int i = 0; i < N; ++i)
    {
        const Op &o = ops[i];
        if (o.cmd == "NEW")
        {
            voir(o.a);
            int id = prochain++;
            ++crees;
            if (detenu[o.a] > 0)
                tuer(detenu[o.a]);
            detenu[o.a] = id;
        }
        else if (o.cmd == "MOVE")
        {
            voir(o.a);
            voir(o.b);
            int idA = detenu[o.a];
            detenu[o.a] = 0;
            if (detenu[o.b] > 0)
                tuer(detenu[o.b]);
            detenu[o.b] = idA;
        }
        else if (o.cmd == "RESET")
        {
            voir(o.a);
            if (detenu[o.a] > 0)
            {
                tuer(detenu[o.a]);
                detenu[o.a] = 0;
            }
        }
        else if (o.cmd == "USE")
        {
            voir(o.a);
            if (detenu[o.a] == 0)
            {
                cout << "NUL " << i + 1 << " " << o.a << "\n";
                ++nuls;
            }
        }
    }

    for (int i = (int)apparition.size() - 1; i >= 0; --i)
    {
        const string &v = apparition[i];
        if (detenu[v] > 0)
        {
            tuer(detenu[v]);
            detenu[v] = 0;
        }
    }

    cout << "CREES " << crees << "\n";
    cout << "DETRUITS " << detruits << "\n";
    cout << "NULS " << nuls << "\n";
    return 0;
}
