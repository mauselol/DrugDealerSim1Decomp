// src: reasoned exe RTTI names the stored vtable FDefaultModuleImpl and gives the 8-byte allocation its object size; module registration code stores this function as that type's creator
// Original size: 39 bytes
// Flags: /O2 /GS-

void* operator new(unsigned long long size);

// The type's vtable, stored as the object's first field by its constructor.
extern const void* FDefaultModuleImplVTable;

struct FDefaultModuleImpl
{
    const void* VTable; // +0x00
};

FDefaultModuleImpl* CreateDefaultModule()
{
    FDefaultModuleImpl* instance = static_cast<FDefaultModuleImpl*>(operator new(sizeof(FDefaultModuleImpl)));
    // Q14: returning inside the guard (rather than storing then returning) preserves the original block layout with identical semantics
    if (instance != nullptr)
    {
        instance->VTable = &FDefaultModuleImplVTable;
        return instance;
    }
    return nullptr;
}
