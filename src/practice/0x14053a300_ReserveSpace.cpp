// src: reasoned from original.asm (no symbol/xref evidence; UE4.21-era game code)
// 0x14053a300 - 78 bytes - flags /O2 /GS-
//
// rcx = request, rdx = ctx. Chain: ctx->Root (rax), Root->Node (r9),
// node->Block (rcx). Fast path: if Block.Cursor + 4 <= Block.End, advance
// Cursor by 4 and return (mov [rcx], rax reuses the computed value).
// Slow path: flag = (request->Flag8 != 0) materialised as an int local whose
// address is passed to node's virtual slot 9 (0x48) together with size 4
// (cl141 keeps the Flag8 load in r8 from entry; the int local lands in the
// caller-shadow slot [rsp+0x30] under a 0x28 frame - same layout as the
// proven 0x1402bfde0 pattern).

struct Block {
    unsigned __int64 Cursor;   // 0x00
    unsigned __int64 End;      // 0x08
};

// g0..g8 occupy slots 0-8 so Grow lands on slot 9 (0x48).
struct Node {
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void g4();
    virtual void g5();
    virtual void g6();
    virtual void g7();
    virtual void g8();
    virtual void Grow(int* flag, int size);   // slot 9 -> 0x48
    Block* Block;                             // 0x08 (after vtable ptr)
};

struct Root {
    char Pad00[0x08];       // 0x00 - 0x07
    Node* Node;             // 0x08
};

struct Ctx {
    Root* Root;             // 0x00
};

struct Request {
    char Pad00[0x08];             // 0x00 - 0x07
    unsigned char Flag8;          // 0x08
};

void ReserveSpace(Request* request, Ctx* ctx) {
    unsigned char enabled = request->Flag8;
    Node* node = ctx->Root->Node;
    Block* block = node->Block;
    if (block->Cursor + 4 <= block->End) {
        block->Cursor += 4;
        return;
    }
    int flag = (enabled != 0);
    node->Grow(&flag, 4);
}
