// address: 0x1404763b0
// name: UDdsSteamHelpersFunctionLibrary::GetConfigBool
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

// The by-value arguments own their buffers; the shared FString only describes the layout.
struct FOwnedString : FString
{
    ~FOwnedString()
    {
        if (Text.Data)
            FMemoryFree(Text.Data);
    }
};

static inline const wchar_t* Chars(const FString& s)
{
    return s.Text.Num ? s.Text.Data : L"";
}

void UDdsSteamHelpersFunctionLibrary::GetConfigBool(FOwnedString section, FOwnedString key, bool& value)
{
    value = false;
    GConfig->GetBool(Chars(section), Chars(key), value, GGameIni);
}
