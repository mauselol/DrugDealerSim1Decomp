// src: reasoned 0x1415a6120 - 14-byte forwarding thunk:
//   sub rsp, 0x28 ; call 0x141866960 ; add rsp, 0x28 ; ret
// The callee at 0x141866960 is a member function (rcx = this, dereferenced for
// its vtable; rdx = payload, spilled and passed on; vtable slot 0x200 is
// invoked after a logging helper). This thunk forwards both registers
// untouched - no argument homes, no field access.

struct PayloadSink;

// Callee at 0x141866960: logs through the sink then dispatches the payload
// through the sink's vtable slot 0x200.
void DispatchPayload(PayloadSink* sink, void* payload);

// src: reasoned 0x1415a6120 - forwards (sink, payload) to DispatchPayload.
void ForwardPayload(PayloadSink* sink, void* payload) {
    DispatchPayload(sink, payload);
    // Q14: the explicit exit label keeps the 0x28 call frame; without it /O2
    // tail-merges this forwarder into a bare `jmp` (5 bytes), while the
    // shipping binary keeps call+ret (14 bytes).
    goto done;
done:
    return;
}
