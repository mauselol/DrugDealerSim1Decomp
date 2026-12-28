// address: 0x14048dde0
// name: UDdsSteamHelpersFunctionLibrary::SetConfigBool
// uses: ConfigSetBool = 0x14057a7b0
// uses: GConfig = 0x142ddbd60
// uses: GGameIni = 0x142de7ff8
// uses: FMemoryFree = 0x1404ec100
#include "types/UDdsSteamHelpersFunctionLibrary.h"

void ConfigSetBool(void* config, const wchar_t* section, const wchar_t* key, bool value, const FString& filename);
void FMemoryFree(void* ptr);
struct FConfigCacheIni;
extern FConfigCacheIni* GConfig;
extern FString GGameIni;

// The game takes both strings by value and frees them here.
void UDdsSteamHelpersFunctionLibrary::SetConfigBool(FString* section, FString* key, bool value)
{
    ConfigSetBool(GConfig, section->Text.Num ? section->Text.Data : L"", key->Text.Num ? key->Text.Data : L"", value, GGameIni);
    if (section->Text.Data)
        FMemoryFree(section->Text.Data);
    if (key->Text.Data)
        FMemoryFree(key->Text.Data);
}
