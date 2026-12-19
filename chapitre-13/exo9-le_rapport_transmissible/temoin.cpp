#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"
#include <cstdio>
#include <string>

using namespace nkentseu;
using namespace nkentseu::threading;

static std::string Ordre(bool hauteDAbord)
{
    NkThreadPool pool(1);
    NkSemaphore feu(0);
    pool.Enqueue([&]() { feu.Acquire(); });
    std::string ordre;
    auto noter = [&](const char *nom) { if (!ordre.empty()) ordre += " puis "; ordre += nom; };
    auto basse = [&]() { noter("basse"); };
    auto haute = [&]() { noter("haute"); };
    if (hauteDAbord)
    {
        pool.EnqueuePriority(haute, +2);
        pool.EnqueuePriority(basse, -2);
    }
    else
    {
        pool.EnqueuePriority(basse, -2);
        pool.EnqueuePriority(haute, +2);
    }
    (void)feu.Release();
    pool.Join();
    return ordre;
}

int main()
{
    std::string a = Ordre(false);
    std::string b = Ordre(true);
    bool okA = (a == "haute puis basse");
    bool okB = (b == "haute puis basse");
    std::printf("basse soumise en premier : obtenu %s, attendu haute puis basse %s\n",
                a.c_str(), okA ? "OK" : "ECHEC");
    std::printf("haute soumise en premier : obtenu %s, attendu haute puis basse %s\n",
                b.c_str(), okB ? "OK" : "ECHEC");
    return (okA && okB) ? 0 : 1;
}
