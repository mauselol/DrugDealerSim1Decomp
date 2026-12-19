// src: reasoned 0x14094b580 - two-level pointer walk: owner +0x8 -> slot,
// slot +0x0 -> component, then vtable slot 0 bool call. The slot pointer is
// null-guarded; the component pointer is not. Returns true on null slot or a
// true result, false otherwise.

// Interface of the object reached through the slot's +0x0 pointer.
struct IComponent {
    virtual bool IsEnabled();
};

// Holder whose first member points at the component.
struct ComponentSlot {
    IComponent* m_component;        // +0x0
};

// Owner object: only the +0x8 slot pointer is evidenced by the disassembly.
struct ComponentOwner {
    unsigned long long m_id;        // +0x0 (not read by this function)
    ComponentSlot* m_slot;          // +0x8

    bool IsOperational();
};

bool ComponentOwner::IsOperational() {
    ComponentSlot* slot = m_slot;
    if (slot != nullptr && !slot->m_component->IsEnabled())
        return false;
    return true;
}
