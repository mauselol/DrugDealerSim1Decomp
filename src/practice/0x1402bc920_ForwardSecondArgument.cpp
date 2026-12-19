// Function: ForwardSecondArgument  VA: 0x1402bc920  size: 17  class: ArgumentForwarder
// src: reasoned the address is referenced from a vtable; the callee body reads only its rcx argument, which becomes this function's second argument
// Status: decompiled
// Original pseudocode (private, not committed beyond this summary):
//   run the target routine on the forwarded argument, ignoring the host object
//
// Differential test: seeded argument cases -> callee-entry registers and return state
// Byte match (bonus, if any): attempted

struct TargetObject {
    void RunTargetRoutine();
};

struct ArgumentForwarder {
    void ForwardSecondArgument(TargetObject* Object);
};

void ArgumentForwarder::ForwardSecondArgument(TargetObject* Object) {
    Object->RunTargetRoutine();
// Q14: the exit label keeps the original call-and-return frame instead of a tail jump
Cleanup:
    return;
}
