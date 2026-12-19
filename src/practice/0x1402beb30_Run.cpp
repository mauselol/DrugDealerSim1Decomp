// src: reasoned 0x1402beb30
// Original size: 74 bytes
// Flags: /O2 /GS-
// Shape: guard on active/service, virtual probe (slot 4), then a conditional
// dispatch (slot 9). The condition is re-read after the first call, which is
// why [rbx+0x10] is tested twice.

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

    bool Run();
};

bool Manager::Run() {
    if (active != 0) {
        if (service != nullptr && service->v4()) {
            (active != 0 ? service : nullptr)->v9();
        }
    }
    return true;
}
