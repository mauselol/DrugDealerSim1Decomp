// src: reasoned - original.asm shows /Od home-store codegen: the int parameter
// is spilled to [rsp+8] before the frame is allocated, the comparison result is
// kept in a stack bool byte ([rsp]) and reloaded with movzx before return.
// This is an unoptimized build of a simple positivity predicate.
// Q8: byte-exact only at /Od (probe: MATCH, 34/34 bytes). At the pack's /O2 the
// optimizer folds the whole body to `test ecx,ecx; setg al; ret` (6 bytes), so
// /O2 can never reproduce the home-store + local-byte + movzx shape.

bool IsPositive(int value) {
    bool result;
    if (value > 0)
        result = true;
    else
        result = false;
    return result;
}
