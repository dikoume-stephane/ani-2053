#include "NkRef/NkRefFile.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkref;

int main()
{
    uint8 sourceA[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    uint8 sourceB[4] = {9, 10, 11, 12};

    NkRefBoard board;
    board.items.Clear();
    board.strokes.Clear();
    NkRefItem a;
    a.pos = {10.0f, -20.0f};
    a.scale = 0.5f;
    a.rotationDeg = 45.0f;
    a.opacity = 0.75f;
    a.texW = 128;
    a.texH = 96;
    NkRefItem b;
    b.pos = {300.0f, 40.0f};
    b.scale = 2.0f;
    b.mirrorX = 1;
    b.texW = 64;
    b.texH = 64;
    board.items.PushBack(a);
    board.items.PushBack(b);

    NkRefStroke st;
    st.r = 255;
    st.g = 0;
    st.b = 0;
    st.a = 255;
    st.widthWorld = 3.0f;
    st.points.PushBack({0.0f, 0.0f});
    st.points.PushBack({10.0f, 5.0f});
    board.strokes.PushBack(st);

    NkRefView view;
    view.center = {12.5f, -40.0f};
    view.zoom = 2.0f;

    NkVector<uint8> out;
    NkRefFileImage imgs[2]; imgs[0].data = sourceA; imgs[0].size = sizeof(sourceA); imgs[1].data = sourceB; imgs[1].size = sizeof(sourceB);
    NkRefSerialize(out, board, imgs, view, true, true);

    // Relire
    NkVector<nkref::NkRefLoadedItem> loaded;
    NkVector<nkref::NkRefStroke> strokes;
    NkRefView viewLue;
    bool dark = false, grid = false;
    bool lu = NkRefDeserialize(out.Data(), out.Size(), loaded, strokes, viewLue, dark, grid);

    // Reconstruire une planche a partir de ce qui a ete relu
    NkRefBoard board2;
    board2.items.Clear();
    board2.strokes.Clear();
    for (size_t i = 0; i < loaded.Size(); ++i)
    {
        NkRefItem it;
        it.pos = loaded[i].item.pos;
        it.scale = loaded[i].item.scale;
        it.rotationDeg = loaded[i].item.rotationDeg;
        it.opacity = loaded[i].item.opacity;
        it.mirrorX = loaded[i].item.mirrorX;
        it.mirrorY = loaded[i].item.mirrorY;
        it.texW = loaded[i].item.texW;
        it.texH = loaded[i].item.texH;
        board2.items.PushBack(it);
    }
    for (size_t i = 0; i < strokes.Size(); ++i) board2.strokes.PushBack(strokes[i]);
        // Les octets source sont relus dans loaded[i].src mais la reecriture utilise le meme tableau imgs.
    NkVector<uint8> out2;
    NkRefSerialize(out2, board2, imgs, viewLue, dark, grid);

    bool identiques = (out.Size() == out2.Size());
    if (identiques)
        for (size_t i = 0; i < out.Size(); ++i)
            if (out[i] != out2[i])
            {
                identiques = false;
                break;
            }

    std::printf("octets : %d, relu : %s, identiques : %s\n",
                (int)out.Size(), lu ? "OUI" : "NON", identiques ? "OUI" : "NON");
    return identiques ? 0 : 1;
}



