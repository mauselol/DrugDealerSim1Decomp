// address: 0x140471a50
// name: Unknown_140471a50
#include "core.h"

struct FGridParams
{
    uint8 unknown_000[0x20];
    double minX;                                                // 0x20
    double minY;                                                // 0x28
    uint8 unknown_030[0x38];
    double cellWidth;                                           // 0x68
    double cellHeight;                                          // 0x70
};

struct FGridCell
{
    uint8 unknown_000[0x28];
    FGridParams* grid;                                          // 0x28
    uint8 unknown_030[0x58];
    float startX;                                               // 0x88
    int32 cellX;                                                // 0x8c
    int32 cellY;                                                // 0x90
    float startY;                                               // 0x94
    float left;                                                 // 0x98
    float right;                                                // 0x9c
    float top;                                                  // 0xa0
    float bottom;                                               // 0xa4
    uint8 unknown_0a8[0x4];
    bool firstX;                                                // 0xac
    bool lastX;                                                 // 0xad
    bool firstY;                                                // 0xae
    bool lastY;                                                 // 0xaf
};

void Unknown_140471a50(FGridCell* self)
{
    self->left = (float)(self->startX * self->grid->cellWidth + self->grid->minX);
    self->right = (float)((float)(self->cellX + 1) * self->grid->cellWidth + self->grid->minX);
    self->top = (float)(self->startY * self->grid->cellHeight + self->grid->minY);
    self->bottom = (float)((float)(self->cellY + 1) * self->grid->cellHeight + self->grid->minY);
    self->firstX = self->cellX == 0;
    self->lastX = self->cellX >= 8;
    self->firstY = self->cellY == 0;
    self->lastY = self->cellY >= 8;
}
