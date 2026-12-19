// src: reasoned 0x1402be080
// Original size: 76 bytes
// Flags: /O2 /GS-
// Same guard/probe shape as its bool sibling, but void, so both slot-9
// dispatches become tail jumps after the frame is torn down.

struct IService {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool v4();   // slot 4 -> [rax+0x20]
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();   // slot 9 -> [rax+0x48]
};

struct Manager {
    void* pad0;         // +0x00
    IService* service;  // +0x08
    int active;         // +0x10

    void Run();
};

void Manager::Run() {
    if (active != 0) {
        if (service != nullptr && service->v4()) {
            (active != 0 ? service : nullptr)->v9();
        }
    }
}
