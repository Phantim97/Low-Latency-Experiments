#include "tiles.h"

int main()
{
    constexpr size_t num_strips = 7;
    TileLayout t(num_strips, generate_strips());
    t.run();
    return 0;
}