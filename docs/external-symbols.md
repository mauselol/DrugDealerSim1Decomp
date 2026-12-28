# External declarations at 1384cfb0

The checker found 14 conflicting addresses among references without a submitted definition.
To reproduce the list, use this revision of `dds.py` with the sources and headers from `1384cfb0`
and run `python dds.py verify`. CI uses the same grouping but trusts the declared addresses.
The report below gives raw MSVC symbols and hexadecimal relocation offsets from each function's start.

## What the targets and callers establish

These are working declarations for this build. A single address can serve several template
instantiations. Neither the original template names nor whether the linker folded them is known.

| Function | Evidence and choice |
|---|---|
| `0x1411954d0` | Saves the second float across calls and forwards it. `Tick` supplies delta time; both wrappers must forward it too. The common actor base is opaque. |
| `0x140245dd0` | Rounds the previous bit count to words, uses inline words or the secondary pointer and reads the new capacity from the bit array. Share `FAllocationBits`. |
| `0x1402468e0` | Grows four-byte elements. Callers include floats and integer entrance indices. Keep an opaque array pointer and the previous count supplied by callers. |
| `0x140246b70` | Same pattern with a 16-byte stride, used for both strings and sparse free slots. Neither growth routine needs the element's C++ type. |
| `0x14029ed40` | Reads the string through the third argument, writes an index through the second and returns that address. Pointer versus reference is indistinguishable here. The chain link is at `0x18` in a `0x20`-byte entry. |
| `0x1404d4ff0` | Forwards the copy arguments to `0x141e3e34a` and returns the original destination. Use the same byte count and source type. |
| `0x1405cb260` | Both return paths return the supplied string buffer. One caller forwards the result. |
| `0x1407462c0` | Returns the constructed object selected by the class argument. Only the caller choosing that class knows the concrete result type. |
| `0x141174200` | Initializes the object and returns its address. Model the constructor-like helper as returning the opaque receiver. |
| `0x141192150` | Reads common receiver fields and forwards only the low byte of the flag. All submitted callers pass zero; a Boolean interpretation is possible. |
| `0x141e3e34a` | The import slot resolves to `memcpy` despite the existing `FMemoryMove` label. Use destination return, const source and 64-bit size. Don't assume overlap support. |

| Data | Evidence and choice |
|---|---|
| `0x141fa1730`, `0x141fa1968` | Constructors install each address at offset zero. The first eight entries of each table point into executable code. Use arrays of opaque pointers; lengths and slot signatures are unknown. |
| `0x142ddbd60` | Both config operations load a pointer. The getter uses `FConfigCacheIni`; the setter only needs its forward declaration. |

## Layout limits

`FIntSet`, `FStringIntMap` and `FTriggeredEffectSet` share the sparse array layout, inline
hash bucket and hash size offsets. The integer, string pair and effect slots have different
strides (12, 32 and 16 bytes). `FSparseElements` transfers storage without interpreting the
slots. The owning by-value effect set adds lifetime operations without changing the layout.
The checks cover the reconstructed fields, not every type in the project. COFF alone cannot
distinguish different bodies of the same named struct.

## Baseline diagnostics

```text
0x140245dd0: conflicting external declarations
  ?ResizeBitArray@@YAXPEAUFBitArray@@H@Z in 140466800.cpp: +6c; 140466a60.cpp: +6c; 140466cc0.cpp: +6c
  ?ResizeBitArray@@YAXPEAUFIndexBits@@H@Z in 1404718e0.cpp: +42
  ?ResizeBitArray@@YAXPEAUFSetBits@@H@Z in 140462260.cpp: +4df; 140465c80.cpp: +3a; 140465cf0.cpp: +3a; 1404696b0.cpp: +119; 1404746d0.cpp: +50
  ?ResizeBitArray@@YAXPEAXH@Z in 140465c10.cpp: +3a; 14046dbe0.cpp: +24a; 140470690.cpp: +22a; 1404796d0.cpp: +1d1
0x1402468e0: conflicting external declarations
  ?TArrayFloatResizeGrow@@YAXPEAU?$TArray@M@@H@Z in 140485c80.cpp: +e5, +109; 140490db0.cpp: +55; 140490fb0.cpp: +55; 140491070.cpp: +55; 1404912f0.cpp: +55
  ?TArrayFloatResizeGrow@@YAXPEAXH@Z in 1404656b0.cpp: +115; 140470ac0.cpp: +b5, +d5; 140474cb0.cpp: +113; 14047b480.cpp: +45, +64, +83; 140487a60.cpp: +f5, +135; 140488030.cpp: +74; 140489dc0.cpp: +52; 14048f5e0.cpp: +78; 140490530.cpp: +65; 140490ec0.cpp: +55
0x140246b70: conflicting external declarations
  ?TArrayFStringResizeGrow@@YAXPEAU?$TArray@UFElement@@@@H@Z in 140469300.cpp: +69
  ?TArrayFStringResizeGrow@@YAXPEAU?$TArray@UFString@@@@H@Z in 140468a80.cpp: +7d
0x14029ed40: conflicting external declarations
  ?StringIntMapFindId@@YAPEAUFSetElementId@@PEBXPEAU1@AEBUFString@@@Z in 1404781a0.cpp: +20, +52
  ?StringIntMapFindId@@YAPEAUFSetElementId@@PEBXPEAU1@PEBUFString@@@Z in 140478230.cpp: +36, +6b; 14047b2d0.cpp: +1d; 14047b320.cpp: +36; 140484820.cpp: +5c, +71
0x1404d4ff0: conflicting external declarations
  ?FMemoryCopy@@YAPEAXPEAXPEB_WH@Z in 140470be0.cpp: +89, +b4; 14048f5e0.cpp: +ad, +14d
  ?FMemoryCopy@@YAXPEAXPEBX_K@Z in 1404992c0.cpp: +31
0x1405cb260: conflicting external declarations
  ?FNameToString@@YAPEAUFString@@PEBUFName@@PEAU1@@Z in 140484170.cpp: +86, +c6, +fc, +1a9, +27e
  ?FNameToString@@YAXPEBUFName@@PEAUFString@@@Z in 140478230.cpp: +20; 14047b320.cpp: +20
0x1407462c0: conflicting external declarations
  ?StaticConstructObject_Internal@@YAPEAVUAbsorbedSubstanceComp@@PEAX0UFName@@II0_N02@Z in 1404696b0.cpp: +78
  ?StaticConstructObject_Internal@@YAPEAVUEB_BaseFactors@@PEAX0UFName@@II0_N02@Z in 140473760.cpp: +75; 140473890.cpp: +81
  ?StaticConstructObject_Internal@@YAPEAVUEB_BodyHealth@@PEAX0UFName@@II0_N02@Z in 140473bd0.cpp: +75; 140473cf0.cpp: +81
  ?StaticConstructObject_Internal@@YAPEAVUEB_BrainFunctions@@PEAX0UFName@@II0_N02@Z in 1404739f0.cpp: +75; 140473ad0.cpp: +81
  ?StaticConstructObject_Internal@@YAPEAVUEB_Perception@@PEAX0UFName@@II0_N02@Z in 140473fb0.cpp: +7a; 140474060.cpp: +81
  ?StaticConstructObject_Internal@@YAPEAVUEB_Physical@@PEAX0UFName@@II0_N02@Z in 140474110.cpp: +78; 140474210.cpp: +81
  ?StaticConstructObject_Internal@@YAPEAVUEB_Spirit@@PEAX0UFName@@II0_N02@Z in 140474320.cpp: +75; 140474420.cpp: +81
  ?StaticConstructObject_Internal@@YAPEAXPEAX0UFName@@II0_N02@Z in 140465270.cpp: +7b, +d9, +139, +199, +1f9; 14047c120.cpp: +73, +f6, +172, +22d, +2a5; 14047c400.cpp: +86, +116, +1a7, +274, +2f8
0x141174200: conflicting external declarations
  ?Unknown_141174200@@YAPEAXPEAX@Z in 14045eb70.cpp: +a; 14045ebc0.cpp: +a; 14045ef90.cpp: +a; 1404601c0.cpp: +a; 140460340.cpp: +a; 140462230.cpp: +a; 140463530.cpp: +a
  ?Unknown_141174200@@YAXPEAX@Z in 14045e5a0.cpp: +a; 14045e5d0.cpp: +e; 14045eea0.cpp: +a; 14045efc0.cpp: +a; 14045f0e0.cpp: +e; 140460200.cpp: +a; 140460250.cpp: +e; 140461f10.cpp: +a; 140461f60.cpp: +a; 140461fd0.cpp: +a; 140462160.cpp: +e; 140462260.cpp: +2c; 1404627f0.cpp: +a; 1404628f0.cpp: +a
0x141192150: conflicting external declarations
  ?Unknown_141192150@@YAXPEAVAAS_Alkaloid@@H@Z in 14045ddf0.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_Amfetamina@@H@Z in 14045de50.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_Diamorfina@@H@Z in 14045df10.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_Ergolina@@H@Z in 14045df70.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_MDMA@@H@Z in 14045dfd0.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_Metaamfetamina@@H@Z in 14045e030.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_Piperydyna@@H@Z in 14045e090.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_Psylocybina@@H@Z in 14045e0f0.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_THC@@H@Z in 14045e150.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_THCSativa@@H@Z in 14045e320.cpp: +4d
  ?Unknown_141192150@@YAXPEAVAAS_Tryptamina@@H@Z in 14045e540.cpp: +4d
  ?Unknown_141192150@@YAXPEAXH@Z in 140461270.cpp: +22; 1404612b0.cpp: +22; 1404612f0.cpp: +22; 140461330.cpp: +22; 140461370.cpp: +22; 1404613b0.cpp: +22; 1404613f0.cpp: +22; 140461430.cpp: +22; 140461470.cpp: +22; 1404614b0.cpp: +22; 1404614f0.cpp: +22
0x1411954d0: conflicting external declarations
  ?Unknown_1411954d0@@YAXPEAVAWorldTimeAndConditions@@M@Z in 1404931d0.cpp: +12
  ?Unknown_1411954d0@@YAXPEAX@Z in 140491420.cpp: +1; 140491430.cpp: +12
0x141e3e34a: conflicting external declarations
  ?FMemoryMove@@YAPEAXPEAXPEBX_K@Z in 140463850.cpp: +187, +1d6, +251, +2a0, +3b0; 140466780.cpp: +5a; 1404757b0.cpp: +61
  ?FMemoryMove@@YAPEAXPEAXPEB_W_K@Z in 140463690.cpp: +b5, +ef; 140470be0.cpp: +127, +19a; 14048f5e0.cpp: +120, +425
  ?FMemoryMove@@YAXPEAXPEBX_K@Z in 1404635b0.cpp: +92; 1404665c0.cpp: +141
0x141fa1730: conflicting external declarations
  ?VTable_141fa1730@@3QBQEAXB in 140463eb0.cpp: +11
  ?VTable_141fa1730@@3_KA in 140465270.cpp: +1a
0x141fa1968: conflicting external declarations
  ?VTable_141fa1968@@3DA in 14045ddf0.cpp: +11; 14045de50.cpp: +11; 14045df10.cpp: +11; 14045df70.cpp: +11; 14045dfd0.cpp: +11; 14045e030.cpp: +11; 14045e090.cpp: +11; 14045e0f0.cpp: +11; 14045e150.cpp: +11; 14045e320.cpp: +11; 14045e540.cpp: +11; 14045ebc0.cpp: +15; 140460200.cpp: +15
  ?VTable_141fa1968@@3QBQEAXB in 14045eb70.cpp: +11; 1404601c0.cpp: +15; 140462230.cpp: +15; 140463530.cpp: +11
  ?VTable_141fa1968@@3_KA in 14045e5a0.cpp: +11; 14045e5d0.cpp: +19; 14045f0e0.cpp: +19; 140460250.cpp: +19; 140461f10.cpp: +15; 140462160.cpp: +19; 1404628f0.cpp: +15
0x142ddbd60: conflicting external declarations
  ?GConfig@@3PEAUFConfigCacheIni@@EA in 1404763b0.cpp: +38
  ?GConfig@@3PEAXEA in 14048dde0.cpp: +35
```
