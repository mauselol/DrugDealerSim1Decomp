// src: reasoned - disassembly calls the function pointer stored at object+8
// with three forwarded arguments (rcx<-a, rdx<-b, r8<-c), then returns true
// via `mov al,1`. The object pointer itself is kept in r11 while the argument
// registers are shuffled, which is exactly the codegen for a member function
// pointer call.

struct EventHandler
{
    void* Owner;                                  // offset 0, not touched here
    void (*OnEvent)(void* Arg1, void* Arg2, void* Arg3); // offset 8
};

bool DispatchEvent(EventHandler* Self, void* Arg1, void* Arg2, void* Arg3)
{
    Self->OnEvent(Arg1, Arg2, Arg3);
    return true;
}
