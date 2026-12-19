// src: ghidra 0x140549e60
// Original size: 37 bytes
// Flags: /O2 /GS-
// Recursive factorial: base case n=0 returns 1, recursive case returns n * factorial(n-1)
// Assembly shows: push rbx, sub rsp 0x20, mov ebx/ecx, test/jne, lea eax [rcx+1] for base, dec ecx/call/imul for recursive

int factorial(int n) {
    if (n == 0) {
        return 1;
    }
    return n * factorial(n - 1);
}
