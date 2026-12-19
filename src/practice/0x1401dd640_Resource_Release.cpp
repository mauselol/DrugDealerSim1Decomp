// src: reasoned from original.asm - resource release / shutdown
// 0x1401dd640, 80 bytes, /O2 /GS-

// Object reached through Resource::m_callback; +0x18 holds the invoke pointer.
struct CallbackTarget {
    void* m_pad00[3];                 // +0x00
    void (*m_invoke)(void* context);   // +0x18
};

struct Resource {
    void* m_owner;             // +0x00
    CallbackTarget* m_callback; // +0x08
    int m_state;               // +0x10
    void* m_pad18[3];          // +0x18
    void* m_context;           // +0x30
};

int Resource_Release(Resource* self) {
    if (!self)
        return 8;
    int rc;
    if (!self->m_callback || !self->m_context) {
        rc = 1;
    } else {
        self->m_callback->m_invoke(self->m_context);
        self->m_callback = 0;
        self->m_owner = 0;
        self->m_context = 0;
        rc = 0;
    }
    self->m_state = rc;
    return rc;
}
