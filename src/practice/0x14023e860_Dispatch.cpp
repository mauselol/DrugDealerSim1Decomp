// src: reasoned 0x14023e860 - indirect dispatcher: invokes the callback stored at
// +0x08 of the dispatcher with (code, payload, flags) and reports success.
// Shape (35 bytes, /O2 /GS-): sub rsp,0x28; save args; call [r11+8]; mov al,1; ret

typedef void (*DispatchCallback)(unsigned char code, void* payload, unsigned int flags);

struct Dispatcher {
    void* Owner;                 // +0x00
    DispatchCallback Callback;   // +0x08
};

bool Dispatch(Dispatcher* self, unsigned char code, void* payload, unsigned int flags) {
    self->Callback(code, payload, flags);
    return true;
}
