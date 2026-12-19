// src: reasoned - the indirect call resolves through the import table to
// ole32!CoTaskMemFree (IAT slot at VA 0x141EA39E8). The routine frees a COM
// task-allocated block held at object offset +0x18 and clears the slot.

extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* pv);

// Shared type not yet promoted to include/: private layout kept minimal.
struct CoTaskMemOwner {
    void* m_pReserved00;  // +0x00
    void* m_pReserved08;  // +0x08
    void* m_pReserved10;  // +0x10
    void* m_pBlock;       // +0x18  COM task-allocated block
    void Release();
};

void CoTaskMemOwner::Release() {
    if (m_pBlock) {
        CoTaskMemFree(m_pBlock);
        m_pBlock = nullptr;
    }
}
