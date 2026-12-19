// src: reasoned - pointer argument, the qword at offset 0 is tested against null
// Q8: unoptimized build - the argument is homed to shadow space and reloaded, and
//     the bool result goes through a byte local; reproduces only at /Od.

struct FNode
{
    void* Child;
};

bool HasNoChild(FNode* Node)
{
    bool Result;
    if (Node->Child == nullptr)
        Result = true;
    else
        Result = false;
    return Result;
}
