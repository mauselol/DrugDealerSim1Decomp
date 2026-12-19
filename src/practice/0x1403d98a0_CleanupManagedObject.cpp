// 0x1403d98a0 - Object cleanup/shutdown
// src: reasoned from original.asm analysis

#include <cstdint>

#pragma pack(push, 1)
struct CleanupInterface {
    virtual void Slot0() = 0;           // +0x00
    virtual void Slot1() = 0;           // +0x08
    virtual void Shutdown() = 0;        // +0x10 (called at [rax+0x10])
    virtual ~CleanupInterface() = default;
};

struct ManagedObject {
    uint8_t unknown0[0x70];             // +0x00-0x6F
    uint8_t m_flag70;                   // +0x70
    uint8_t gap1[0x27];                 // +0x71-0x97
    uint8_t m_flag98;                   // +0x98
    uint8_t gap2[0x7];                  // +0x99-0x9F
    CleanupInterface* m_cleanupPtr;     // +0xA0
    uint8_t gap3[0x8];                  // +0xA8-0xAF
    uint8_t m_flagB0;                   // +0xB0
};
#pragma pack(pop)

extern "C" void CleanupManagedObject(ManagedObject* self) {
    // src: reasoned from original.asm - flag_98 check and clear
    if (self->m_flag98) {
        self->m_flag98 = 0;
    }
    
    // src: reasoned from original.asm - flag_B0 check and clear
    if (self->m_flagB0) {
        self->m_flagB0 = 0;
    }
    
    // src: reasoned from original.asm - virtual call via cleanup_ptr
    CleanupInterface* ptr = self->m_cleanupPtr;
    if (ptr) {
        ptr->Shutdown();  // vtable slot 2 (offset 0x10)
        self->m_cleanupPtr = nullptr;
    }
    
    // src: reasoned from original.asm - clear flag_70
    self->m_flag70 = 0;
}
