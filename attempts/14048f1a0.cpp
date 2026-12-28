// address: 0x14048f1a0
// name: UShiroBlueprint::SimpleGrid
// attempt: 16 of 16 bytes right, 4 of 6 instructions match
#include "types/UShiroBlueprint.h"

void UShiroBlueprint::SimpleGrid(float spacingX, float spacingY, int32 width, int32 index, float& x, float& y)
{
    if (index < width) {
        x = index * spacingX;
        y = 0.0f;
    } else {
        int32 column = index % width;
        x = column * spacingX;
        y = ((index - column) / width) * spacingY;
    }
}
