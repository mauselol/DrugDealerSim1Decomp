// src: reasoned - the indirect call resolves through the import table to
// kernel32!ReleaseMutex (IAT slot at VA 0x141EA2640). The routine releases
// the globally held mutex handle, if any, and clears the handle slot.

extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* hMutex);
extern void* g_MutexHandle;

void ReleaseGlobalMutex() {
    if (g_MutexHandle != nullptr) {
        ReleaseMutex(g_MutexHandle);
        g_MutexHandle = nullptr;
    }
}
