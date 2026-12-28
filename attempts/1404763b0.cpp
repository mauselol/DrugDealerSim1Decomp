// address: 0x1404763b0
// name: UDdsSteamHelpersFunctionLibrary::GetConfigBool
// attempt: 17 of 114 bytes right, 13 of 32 instructions match
// uses: GConfig = 0x142ddbd60
// uses: GGameIni = 0x142de7ff8
// uses: FConfigCacheIni::GetBool = 0x14056c000
// uses: FMemoryFree = 0x1404ec100
#include "types/UDdsSteamHelpersFunctionLibrary.h"

struct FConfigCacheIni
{
    bool GetBool(const wchar_t* section, const wchar_t* key, bool& value, const FString& filename);
};

extern FConfigCacheIni* GConfig;
extern FString GGameIni;
void FMemoryFree(void* ptr);

// The game reads both strings from the arguments again after the call, which points to an FString destructor.
// A struct with one gives emitted members, which 'check' refuses, so it is still missing here.
static inline const wchar_t* Chars(const FString& s)
{
    return s.Text.Num ? s.Text.Data : L"";
}

static inline void Free(FString& s)
{
    if (s.Text.Data)
        FMemoryFree(s.Text.Data);
}

void UDdsSteamHelpersFunctionLibrary::GetConfigBool(FString section, FString key, bool& value)
{
    value = false;
    GConfig->GetBool(Chars(section), Chars(key), value, GGameIni);
    Free(section);
    Free(key);
}
