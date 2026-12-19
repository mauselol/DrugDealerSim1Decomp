// src: reasoned from original.asm 0x140fd74c0
// 35 bytes: load the manager pointer at +0x1f0, take its runner subobject at
// +0x10, call the runner's slot-2 virtual with arg2 forwarded in rdx, then
// return arg2 unchanged (saved across the call in rbx).
// Flags: /O2 /GS-

struct Job;

struct IRunner {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Run(Job* job);  // slot 2 (+0x10)
};

struct Manager {
    char Pad00[0x10];
    IRunner Runner10;  // vptr lives at +0x10
};

struct Owner {
    char Pad00[0x1f0];
    Manager* Manager1f0;
};

Job* SubmitJob(Owner* self, Job* job) {
    self->Manager1f0->Runner10.Run(job);
    return job;
}
