# UE 4.21.2 engine source (cite, don't decompile)

Local tree: `C:\drugdealersimdecomp\UnrealEngine-4.21.2-release\`
(Build.version: 4.21.2, `++UE4+Release-4.21`; matches the game's CL-4753647 line.)
Private educational use only; never published.

## When to use it
- A function is stock engine code -> cite `// src: UE4.21 Engine/Source/.../File.cpp`
  and stop decompiling it.
- You need exact UE types, class layouts, inline bodies (FVector, TArray,
  FString, UObject internals, memory allocators, math helpers).
- You need to know whether a helper is engine (in scope of Epic's tree) or
  game-specific (Byterunners' `/Script/DrugDealerSimulator` module).

## Evidence available
- `C:\dds-root\dds-decomp\inventory\engine-source-paths.csv` - 264 engine source paths
  extracted from the exe (all present in the tree).
- `C:\dds-root\dds-decomp\inventory\engine-functions.csv` - 595 functions with string
  xrefs to those paths (candidates: cite-first, verify before trusting).

## Rules
- A string xref is evidence, not proof: the function may be game code with an
  inlined engine assert. Check the body against the cited source before closing.
- Never copy Epic's source into game units (Q12): include/cite, don't paste.
