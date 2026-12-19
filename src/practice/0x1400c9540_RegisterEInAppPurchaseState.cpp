// 0x1400c9540 - static registration stub for the reflected enum EInAppPurchaseState.
// src: string  the stub loads "EInAppPurchaseState" and "/Script/OnlineSubsystem" from .rdata
// src: reasoned  the first argument is a lazy constructor that caches the enum object,
//               and the helper takes (constructor, package, name, flags, user data).

struct UEnum;

// Lazily constructs the UEnum object for EInAppPurchaseState and caches it in a global.
extern "C" UEnum* ConstructEInAppPurchaseStateEnum();

// Reflection name data referenced by the stub.
extern "C" const wchar_t OnlineSubsystemPackagePath[];   // "/Script/OnlineSubsystem"
extern "C" const wchar_t EInAppPurchaseStateEnumName[];  // "EInAppPurchaseState"

// Registers a reflected enum with the script type registry.
extern "C" void RegisterScriptEnum(UEnum* (*enumConstructor)(),
                                   const wchar_t* packagePath,
                                   const wchar_t* enumName,
                                   int flags,
                                   void* userData);

void RegisterEInAppPurchaseState()
{
    RegisterScriptEnum(&ConstructEInAppPurchaseStateEnum, OnlineSubsystemPackagePath,
                       EInAppPurchaseStateEnumName, 0, nullptr);
}
