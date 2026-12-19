// src: reasoned - loads the service pointer from object+8, calls vtable slot 3
// with (void* Arg1, int Arg2), stores the result through Out and returns Out.

struct IService
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Lookup(void* Arg1, int Arg2);
};

struct ServiceOwner
{
    void* Field0;
    IService* Service; // offset 8
};

void* LookupAndStore(ServiceOwner* Self, void** Out, void* Arg1, int Arg2)
{
    *Out = Self->Service->Lookup(Arg1, Arg2);
    return Out;
}
