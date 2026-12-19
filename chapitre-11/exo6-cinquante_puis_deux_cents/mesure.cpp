#include "NkRef/NkRefFile.h"
#include "NKTime/NkChrono.h"

#include <cstdio>
#include <cstdlib>

using namespace nkentseu;
using namespace nkref;

int main(int argc, char **argv) {
    int N = (argc > 1) ? std::atoi(argv[1]) : 50;
    if (N < 1) N = 1;

    uint8 source[1000];
    for (int i = 0; i < 1000; ++i) source[i] = (uint8)(i * 7 + 3);

    NkRefBoard board;
    board.items.Clear();
    board.strokes.Clear();
    NkVector<NkRefFileImage> images;
    for (int i = 0; i < N; ++i) {
        NkRefItem it;
        it.pos = { (float32)(i * 120), 0.0f };
        it.texW = 100;
        it.texH = 80;
        board.items.PushBack(it);
        NkRefFileImage img;
        img.data = source;
        img.size = sizeof(source);
        images.PushBack(img);
    }

    NkRefView view;
    NkVector<uint8> out;
    bool dark = true, grid = true;

    NkChrono chronoEcriture;
    for (int i = 0; i < 20; ++i)
        NkRefSerialize(out, board, images.Data(), view, dark, grid);
    float64 msEcriture = chronoEcriture.Elapsed().ToMilliseconds() / 20.0;

    NkVector<nkref::NkRefLoadedItem> loaded;
    NkVector<nkref::NkRefStroke> strokes;
    NkRefView viewLue;
    bool darkLue = true, gridLue = true;
    NkChrono chronoLecture;
    for (int i = 0; i < 20; ++i)
        NkRefDeserialize(out.Data(), out.Size(), loaded, strokes, viewLue, darkLue, gridLue);
    float64 msLecture = chronoLecture.Elapsed().ToMilliseconds() / 20.0;

    std::printf("images : %d, octets : %d, ecrire : %.3f ms, relire : %.3f ms\n",
                N, (int)out.Size(), msEcriture, msLecture);
    return 0;
}
