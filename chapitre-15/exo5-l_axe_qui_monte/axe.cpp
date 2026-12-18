#include "NKRenderer/Mesh/NkDAELoader.h"
#include <iostream>

using namespace nkentseu;
using namespace nkentseu::renderer;

static void Afficher(const char *nom, const char *chemin)
{
    NkGLTFMeshData data;
    if (!LoadDAE(NkString(chemin), data))
    {
        std::cout << nom << " : REFUSE\n";
        return;
    }
    std::cout << nom << " : " << (long long)data.vertices.Size() << " sommets\n";
    for (uint32 i = 0; i < (uint32)data.vertices.Size(); ++i)
    {
        const NkVec3f &p = data.vertices[i].pos;
        std::cout << "(" << p.x << ", " << p.y << ", " << p.z << ")\n";
    }
}

int main()
{
    Afficher("zup.dae", "zup.dae");
    Afficher("yup.dae", "yup.dae");
    return 0;
}
