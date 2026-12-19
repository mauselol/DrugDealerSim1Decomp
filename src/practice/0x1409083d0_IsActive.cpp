// src: reasoned 0x1409083d0 - null-guarded virtual call through a pointer held
// at +0x500; vtable slot 2 (+0x10) returns bool. The owner returns
// `pointer != null && slot2()`, so a null pointer yields false.

// Interface of the object reached through the owner's +0x500 pointer.
struct IWidget {
    virtual void Slot0();
    virtual void Slot1();
    virtual bool CheckActive();
};

// Owner object: only the +0x500 widget pointer is evidenced by the disassembly.
struct WidgetOwner {
    unsigned char m_storage[0x500]; // +0x0..+0x4ff (not read by this function)
    IWidget* m_widget;              // +0x500

    bool IsActive();
};

bool WidgetOwner::IsActive() {
    IWidget* widget = m_widget;
    return widget != nullptr && widget->CheckActive();
}
