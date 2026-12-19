// src: reasoned sub rsp,0x28; mov rcx,r9; call; add rsp,0x28; ret forwards the fourth register argument as the callee's first argument

struct TargetObject {
    void RunTargetRoutine();
};

struct ArgumentForwarder {
    void ForwardFourthArgument(void* IgnoredSecond, void* IgnoredThird, TargetObject* Target);
};

void ArgumentForwarder::ForwardFourthArgument(void* IgnoredSecond, void* IgnoredThird, TargetObject* Target) {
    (void)IgnoredSecond;
    (void)IgnoredThird;
    Target->RunTargetRoutine();
// Q14: the exit label keeps the original call-and-return frame instead of a tail jump
Cleanup:
    return;
}
