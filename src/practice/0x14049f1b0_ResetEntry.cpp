// src: reasoned 0x14049f1b0
// Original size: 44 bytes, flags /O2 /GS-
// Evidence (original.asm): the first argument (context/this) is unused - ecx is
// zeroed at entry and reused as the zero value. The real object is the second
// argument: its 16-byte {pointer, pointer} subobject is cleared twice around a
// self-assignment check against a stack temporary, then the trailing pair is
// set to {Index = -1, State = 0}.

struct FPointerPair {
    void* First;
    void* Second;
};

struct FEntryState {
    FPointerPair Pointers;
    int Tail[2];  // Tail[0] = Index (-1), Tail[1] = State (0)
};

void ResetEntry(int Flags, FEntryState* Entry) {
    (void)Flags;
    FPointerPair Empty = {};
    Entry->Pointers.First = Empty.First;
    Entry->Pointers.Second = Empty.Second;
    if (&Entry->Pointers != &Empty) {
        Entry->Pointers.First = Empty.First;
        Entry->Pointers.Second = Empty.Second;
    }
    int NewIndex = -1;
    int NewState = 0;
    Entry->Tail[0] = NewIndex;
    Entry->Tail[1] = NewState;
}
