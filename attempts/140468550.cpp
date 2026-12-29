// address: 0x140468550
// name: UDdsSteamHelpersFunctionLibrary_ActivateSteamOverlayURL
// attempt: 128 of 387 bytes right, 62 of 84 instructions match
// Opens a web page in the Steam overlay; returns false without Steam. Takes over the string.
// uses: __imp_SteamInternal_ContextInit = 0x142da49d0
// uses: SteamContextData = 0x142b4d210
// uses: FMemory_Realloc = 0x1404f8bd0
// uses: ConvertToAnsi = 0x140248ae0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

extern "C" __declspec(dllimport) void* SteamInternal_ContextInit(void* data);
extern uint8 SteamContextData[];
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);
void ConvertToAnsi(char* dest, int32 destLength, const wchar_t* source, int32 sourceLength, char bogus);
void FMemoryFree(void* ptr);
extern "C" uint64 wcslen(const wchar_t* text);

class ISteamFriends
{
    public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void ActivateGameOverlayToWebPage(const char* url);
};

struct FSteamContext
{
    void* client;
    void* user;
    ISteamFriends* friends;
};

static inline FSteamContext* SteamContext()
{
    return (FSteamContext*)SteamInternal_ContextInit(SteamContextData);
}

namespace {
    struct FAnsiBuffer
    {
        char Inline[128];
        char* Secondary;

        FAnsiBuffer() : Secondary(nullptr) {}
        ~FAnsiBuffer()
        {
            if (Secondary)
                FMemoryFree(Secondary);
        }
    };

    struct FAnsiString
    {
        FAnsiBuffer Buffer;
        char* Ptr;
        int32 Length;

        __forceinline FAnsiString(const wchar_t* source)
        {
            if (source)
            {
                int32 length = (int32)wcslen(source);
                int32 size = length + 1;
                Length = length;
                if ((uint32)size > 128 && size != 0)
                    Buffer.Secondary = (char*)FMemory_Realloc(Buffer.Secondary, size, 0);
                uint64 inlineMask = 0ull - (Buffer.Secondary == nullptr);
                Ptr = (char*)((uint64)Buffer.Secondary | (inlineMask & (uint64)Buffer.Inline));
                ConvertToAnsi(Ptr, size, source, size, '?');
            }
            else
            {
                Ptr = nullptr;
                Length = 0;
            }
        }
    };

}

static inline const wchar_t* Chars(const FString& text)
{
    auto textValue = text.Text;
    {
        if (text.Text.Num)
            return textValue.Data;
        return L"";
    }
}

bool UDdsSteamHelpersFunctionLibrary_ActivateSteamOverlayURL(FString url)
{
    if (SteamContext()->user)
    {
        (SteamContext()->friends)->ActivateGameOverlayToWebPage(
        FAnsiString(Chars(url)).Ptr);
        if (url.Text.Data)
            FMemoryFree(url.Text.Data);
        return true;
    }
    if (url.Text.Data)
        FMemoryFree(url.Text.Data);
    return false;
}
