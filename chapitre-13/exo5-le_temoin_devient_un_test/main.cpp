#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string mot;
    int W, H;
    cin >> mot;
    if (!(cin >> W >> H)) return 0;

    vector<vector<int>> tex(H, vector<int>(W));
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x)
            cin >> tex[y][x];

    int k;
    cin >> k;

    int aveugles = 0, echecs = 0;
    for (int t = 0; t < k; ++t)
    {
        string nom, flip;
        cin >> nom >> flip;

        vector<vector<int>> obtenu(H, vector<int>(W));
        for (int y = 0; y < H; ++y)
            for (int x = 0; x < W; ++x)
                cin >> obtenu[y][x];

        bool fx = flip.find('X') != string::npos;
        bool fy = flip.find('Y') != string::npos;

        vector<vector<int>> attendu(H, vector<int>(W));
        for (int y = 0; y < H; ++y)
        {
            for (int x = 0; x < W; ++x)
            {
                int sx = fx ? W - 1 - x : x;
                int sy = fy ? H - 1 - y : y;
                attendu[y][x] = tex[sy][sx];
            }
        }

        int px = -1, py = -1, a = 0;
        for (int y = 0; y < H && px < 0; ++y)
            for (int x = 0; x < W; ++x)
                if (attendu[y][x] != tex[y][x])
                {
                    px = x;
                    py = y;
                    a = attendu[y][x];
                    break;
                }

        if (px < 0)
        {
            cout << nom << " AVEUGLE\n";
            ++aveugles;
        }
        else
        {
            int d = 0;
            for (int y = 0; y < H; ++y)
                for (int x = 0; x < W; ++x)
                    if (obtenu[y][x] != attendu[y][x])
                        ++d;
            if (d == 0)
                cout << nom << " PIXEL " << px << " " << py << " ATTENDU " << a << " OK\n";
            else
            {
                cout << nom << " PIXEL " << px << " " << py << " ATTENDU " << a << " ECHEC " << d << "\n";
                ++echecs;
            }
        }
    }

    cout << "AVEUGLES " << aveugles << "\n";
    cout << "ECHECS " << echecs << "\n";
    return 0;
}
