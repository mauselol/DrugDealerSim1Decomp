// src: reasoned 0x14025ca50 (34 bytes, /O2 /GS-)
// Shape: forwards an embedded subobject plus the current slot value to a
// dispatch routine, then clears the slot. The second argument is kept in a
// callee-saved register across the call because it is written afterwards.

struct EmbeddedSubobject {
    void* payload;
};

// Callee at 0x14027d880: receives the embedded subobject and the slot value.
void DispatchEmbedded(EmbeddedSubobject* subobject, void* value);

struct Owner {
    void* header;                 // +0x00
    EmbeddedSubobject embedded;   // +0x08
};

void ClearSlot(Owner* owner, void** slot) {
    DispatchEmbedded(&owner->embedded, *slot);
    *slot = nullptr;
}
