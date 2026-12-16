# Roster-N74 notes (12 functions, all 19 bytes)

Slice: 0x141c8da50, 0x141c93db0, 0x141c93dd0, 0x141c96af0, 0x141c98a30,
0x141c9ea00, 0x141c9ea20, 0x141c9ec90, 0x141ca3570, 0x141ca3f80,
0x141ca4210, 0x141ca4a30 (ICU 53.1, the copy bundled by UE4.21).
3 byte MATCH (/Od), 9 SEMANTIC by in-image differential (8/8 stop-at-entry
+ 8/8 full run each).

## Shapes
- **All 12 are /Od codegen**: the first instruction homes rcx
  (`mov [rsp+8],rcx`) and the body reloads it. /O2 drops the home store and
  shortens every one of them; always build these at /Od.
- **ICU getDynamicClassID wrappers** (the 9 SEMANTIC ones):
  `mov [rsp+8],rcx; sub rsp,0x28; call getStaticClassID; add rsp,0x28; ret`.
  ICU's `UOBJECT_DEFINE_RTTI_IMPLEMENTATION` (uobject.h in the ICU source)
  defines getDynamicClassID() as `return getStaticClassID();` and the latter
  as `static char classID = 0; return &classID;` - so the callee is always a
  2-instruction `lea rax,[rip+classID]; ret`. The only byte diff is the call
  rel32 (first_diff 0xa) - pure relocation.
- **Identification recipe**: scan .rdata for the function VA as a qword
  (vtable slot), walk back while entries are .text pointers to the vtable
  start, read COL at vtable-8 (x64 MSVC COL fields are 32-bit RVAs:
  sig,offset,cdOffset,typeDescRVA,classDescRVA,selfRVA), then the type name
  at base+typeDescRVA+0x10. All 9 landed at slot 1 of their class vtable,
  matching getDynamicClassID right after the destructor slot. Example: vtable
  0x1428fbd88 slot 1 -> .?AVPluralKeywordEnumeration@icu_53@.
- **Home-store getters** (0x141c8da50 double at +0xE0; 0x141c9ea00
  `[this+0x18]->+0x18`; 0x141c9ec90 `&[this+0x18]->+0x20`): plain /Od accessor
  forms byte-match. `&Inner->Member` emits `add rax,imm8` at /Od (not lea).

## Verification recipe used
`semantic_check.py` in the roster-N74 workspace (adapted from roster-N54):
map the PE at its VAs, patch the candidate .text rel32 fields from the COFF
relocation table to the original callee, run orig at its VA and cand at
scratch 0x150000000 in fresh Uc instances, twice per case - stop at callee
entry and full run to sentinel - and compare all GPRs, XMM0-3 and the buffer.
The stock oracle crashes on every home-store function: `mov [rsp+8],rcx`
overwrites the second sentinel qword the oracle stacks at [rsp+8], so the
final `ret` jumps to RCX (BUF) - UC_ERR_READ_UNMAPPED rip 0x200000000. The
first sentinel qword at [rsp] survives, so a full-run differential that stops
at SENTINEL works.

## Provenance
UE4.21 ships the full ICU 53.1 source at
Engine/Source/ThirdParty/ICU/icu4c-53_1/source; RTTI class names come from the
exe's own COL/type descriptors. 0x141c8da50 is called from Calendar-family
methods (Calendar/GregorianCalendar/IslamicCalendar vtables), 0x141c9ea00
from a RuleBasedCollator virtual method.
