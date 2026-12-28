// address: 0x140499230
// name: InverseLerp
// The name is ours, from another solved file, not the game's.

float InverseLerp(float from, float to, float value, bool unbound)
{
    if (!unbound)
    {
        if (from > to)
        {
            return 1.0f - InverseLerp(to, from, value, false);
        }
        if (!(value > from))
        {
            return 0.0f;
        }
        if (value >= to)
        {
            return 1.0f;
        }
        return (value - from) / (to - from);
    }
    if (from > to)
    {
        return 1.0f - (value - to) / (from - to);
    }
    return (value - from) / (to - from);
}
