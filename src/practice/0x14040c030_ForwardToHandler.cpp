// src: reasoned sixth argument becomes the callee first argument and fifth argument equal to 1 becomes the callee bool argument
// Q8: built without optimization; entry home stores and argument reloads in the original bytes show the unoptimized form

void InvokeHandler(void* Target, void* Context, int Index, double Amount, bool Enabled);

int ForwardToHandler(void* IgnoredThis, void* Context, int Index, double Amount, int Mode, void* TargetObject)
{
    // Q14: local copy of the target object kept so the forwarding sequence matches the original bytes
    void* HandlerTarget = TargetObject;
    bool Enabled;
    // Q14: explicit branch assignment keeps the one-or-zero bool form from the original bytes
    if (Mode == 1)
    {
        Enabled = true;
    }
    else
    {
        Enabled = false;
    }
    InvokeHandler(HandlerTarget, Context, Index, Amount, Enabled);
    return 0;
}
