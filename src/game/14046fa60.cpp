// address: 0x14046fa60
// name: Unknown_14046fa60
// Widens the target's eight ranges with the values of the source's two objects.
#include "core.h"

struct Unknown_Values
{
    uint8 unknown_000[0x100];
    float a, b, c, d, e, f, g, h;
};

struct Unknown_Holder
{
    uint8 unknown_000[0xf0];
    Unknown_Values* data;
};

struct Unknown_Source
{
    uint8 unknown_000[0x810];
    Unknown_Holder* high;
    Unknown_Holder* low;
};

void Unknown_14046fa60(Unknown_Values*& out, const Unknown_Source* source)
{
    if (source->high->data->a > out->a)
        out->a = source->high->data->a;
    if (source->low->data->a < out->a)
        out->a = source->low->data->a;
    if (source->high->data->b > out->b)
        out->b = source->high->data->b;
    if (source->low->data->b < out->b)
        out->b = source->low->data->b;
    if (source->high->data->c > out->c)
        out->c = source->high->data->c;
    if (source->low->data->c < out->c)
        out->c = source->low->data->c;
    if (source->high->data->d > out->d)
        out->d = source->high->data->d;
    if (source->low->data->d < out->d)
        out->d = source->low->data->d;
    if (source->high->data->e > out->e)
        out->e = source->high->data->e;
    if (source->low->data->e < out->e)
        out->e = source->low->data->e;
    if (source->high->data->f > out->f)
        out->f = source->high->data->f;
    if (source->low->data->f < out->f)
        out->f = source->low->data->f;
    if (source->high->data->g > out->g)
        out->g = source->high->data->g;
    if (source->low->data->g < out->g)
        out->g = source->low->data->g;
    if (source->high->data->h > out->h)
        out->h = source->high->data->h;
    if (source->low->data->h < out->h)
        out->h = source->low->data->h;
}
