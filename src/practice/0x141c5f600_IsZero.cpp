// src: reasoned - 16-bit argument tested for zero, result returned as bool
// Q8: unoptimized build - the original homes the argument to shadow space and
//     reloads it, and materialises the bool result through a byte local, which
//     only reproduces at /Od (see best_attempts.json for the byte evidence).

bool IsZero(unsigned short Value)
{
    bool Result;
    if (Value == 0)
        Result = true;
    else
        Result = false;
    return Result;
}
