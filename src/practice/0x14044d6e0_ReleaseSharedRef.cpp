// src: reasoned 0x14044d6e0 - shared-reference controller release path.
// Evidence: two int counters at +0x08/+0x0c, two virtual calls ([rax] then [rax+8]
// with edx=1), pointer loaded from the 3rd argument at +0x08 (shared ptr rep field).
// Flags: /O2 /GS-

struct FRefController
{
    virtual void DestroyObject() = 0;
    virtual void DeleteThis(int bDelete) = 0;

    int SharedReferenceCount; // +0x08
    int WeakReferenceCount;   // +0x0c
};

struct FSharedRef
{
    void* Object;               // +0x00
    FRefController* Controller; // +0x08
};

bool ReleaseSharedRef(void* Owner, void* Unused, FSharedRef const& Ref)
{
    FRefController* Controller = Ref.Controller;
    if (Controller != nullptr)
    {
        if (--Controller->SharedReferenceCount == 0)
        {
            Controller->DestroyObject();
            if (--Controller->WeakReferenceCount == 0)
            {
                Controller->DeleteThis(1);
            }
        }
    }
    return false;
}
