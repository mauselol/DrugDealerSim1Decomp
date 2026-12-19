# Relocation-only failures

Symptom: `ddscheck.py compare` shows "instructions identical-in-order=N", first_diff at the
displacement bytes (0x2/0x3/0x4), candidate displacement 0.
Cause: an unlinked COFF object stores 0 in rip-relative/rel32 fields; the linker fills them.
So byte-match is structurally impossible for:
- `lea rax,[rip+global]` / `mov rax,[rip+global]` / `mov byte [rip+global],imm` (globals, strings)
- `jmp rel32` (thunks/adapters)
- `call rel32` to another function

Options, in order of strength:
1. In-image differential (thunks): see tail-call-adapters.md.
2. Unicorn oracle on the original image + C++ harness (globals/strings): compare rax, xmm0
   (float/double bits), writes, and pointee CONTENT (never raw pointers across processes).
3. Cite a known engine/global identity from UE4.21 source if the target is engine code.

Weak-oracle warning: if the global is zero at rest and the harness returns zero too, the test
proves little about the address identity - record that limitation in the row.

Roster-N9 (0x141706f20..0x1418e3d60, all 12 bytes): two-load getters
`mov rax,[rip+slot 0x142fdd7b0]; mov rax,[rax+0x30/0x50/0x70]; ret` fault in the stock oracle
(slot is zero in the .data BSS tail). Seeding the slot with the formula buffer in the
in-image differential makes rax observable and proves the field offset; candidate bytes
relocated to the same slot matched 8/8. Scratch candidate placement must sit within
+/-2 GiB of every rel32/disp32 target or the patched displacement overflows int32
(0x160000000 worked for targets 0x14075xxxx..0x142fxxxxx).

Roster-N14 (0x141b12f04, 0x141b23b1c, all 12 bytes): `movsxd rax,[rcx-4]; sub rcx,rax; jmp rel32`
adjust-and-tail-call thunks. Modelled `(char*)Self - *(int*)((char*)Self-4)` forwarding a second
arg in rdx. 0x141b12f04 byte-MATCHES exactly (its callee immediately follows, so orig rel32 disp=0
coincides with the obj's zero relocation); 0x141b23b1c differs only at 0x8 (jmp rel32) and passed
an 8-case stop-at-entry differential (all regs+writes equal at callee).
Same slice, MSVC delay-load stubs 0x141b39e76..0x141b39ee2 (12 bytes each):
`lea rax,[rip+slot]; jmp __delayLoadHelper2-wrapper (0x141b39dfd)`. The slot qword initially
contains the thunk's own VA. No tested C++ formulation (direct arg, return-helper, local var;
cl141 /O2) emits `lea rax` - all emit `lea rcx,[rip+slot]; jmp` (first_diff 0x2), because the
helper takes its descriptor in rax (linker convention, helper does `mov rdx,rax`). Stop-at-entry
differential (8/8) proves the descriptor pointer value identical (rax orig vs rcx cand) with
pointee = own thunk VA; recorded failed/mismatch since the register assignment genuinely differs.
Stock oracle crashes UC_ERR_FETCH_UNMAPPED rip 0x2b4c2a6 inside the helper for all 10.

Roster-freebuff slice-1 (0x141b85e95..0x141b85f92, all 12 bytes): three PhysX delay-load
groups (helpers 0x141b85dc8 and 0x141b85ec5). Same lea-rax ABI mismatch as N14; candidates
with `&Descriptor` emit `488d0d00000000e900000000` (first_diff 0x2), while a value-load
formulation emits `488b0d...` (first_diff 0x1). Stop-at-entry differential 8/8 each:
orig rax == cand rcx == slot (0x142da45a0..0x142da4880), pointee = own thunk VA, no writes.
Stock oracle crashes UC_ERR_FETCH_UNMAPPED rip 0x2b4c2a6 in helper. Recorded failed/mismatch.

Roster-N15 (0x141b39eee..0x141b85e89, 11 stubs; helpers 0x141b39dfd/0x141b85d43/0x141b85dc8):
identical shape and outcome at cl141 /O2 - `488d0d00000000e900000000`, first_diff 0x2.
Stop-at-entry differential 8/8 each: orig rax == cand rcx == slot, [slot] = own thunk VA,
rdx/r8/r9/rsp/xmm0 equal; stock oracle UC_ERR_FETCH_UNMAPPED rip 0x2b4c2a6. One sibling in
the slice (0x141b852e0, `mov qword [rcx+0x138],0 ; ret`) byte-MATCHES exactly.

Slice-2 note: physx shdfnd delay-load group 2 (0x141b85f9e..0x141b86022, all 12 bytes, helper 0x141b85ec5, slots 0x142da4768..0x142da4888): same lea-rax ABI mismatch; stop-at-entry 8/8, stock oracle crashes rip 0x2b4c2a6, recorded failed/mismatch.

Slice-3 note: physx shdfnd delay-load group 3 (0x141b8602e..0x141b860b2, all 12 bytes, helper 0x141b85ec5, slots 0x142da47a8..0x142da4820): same lea-rax ABI mismatch; stop-at-entry 8/8, stock oracle crashes rip 0x2b4c2a6, recorded failed/mismatch.

Roster-N25 (all 13 bytes): tail adapters 0x141b1d270/0x141b21710/0x141b655d0 relocation-only (first_diff 0x9, instructions identical-in-order=3) verified SEMANTIC by in-image stop-at-callee differential 8/8 (0x141b21710 seed oracle also completes rax=BUF+0x58).
0x141bbb740 is a 13-byte entry block (`mov rdx,[rcx]; test; jne body@0x141bbbf70; ret`) whose body (4x conditional Release(ptr,8) + Release(inner,0x28)) lives in a separate block 0x830 later; a contiguous C++ model compiles to 113B. Verified by hooking the release callee (0x1404665b0) in-image, recording (ptr,size) calls and skipping it: 5 crafted cases (null inner / all-null fields / mixed / all / last-only) orig==cand call sequences; stock oracle crashes in the real free (plain rip 0x141bbbf7a, seed rip 0x1404ec6c5).
ICU-style group 0x141c08e10..0x141cd31c0 (return 0 / string getters gregorian|buddhist|x11-compound-text / global-table getter / first-field getter) carry /Od-style home stores (`mov [rsp+8],rcx`...): at cl141 /O2 candidates drop them (first_diff 0x0/0x1). Stock oracle faults for all of them because the home store overwrites the sentinel dword the oracle stacks at [rsp+8] (ret lands in BUF) - use a stop-at-ret custom oracle (emu until ret addr) + harness instead; 8/8 each.

Slice-4 (0x14091e890, 0x14095ef40, 0x140d13cb0, 0x1410501d0, all 13 bytes): store-then-tail-jmp
relocation-only cases. Candidate prefix byte-identical at cl141 /O2, first_diff 0x9. In-image
stop-at-tail differential 8/8 each: patched cand jmp rel32 to the orig target, writes and
rcx/rdx/r8/r9 equal at callee entry. Stock oracle UC_ERR_READ_UNMAPPED inside callee.
Slice-4 globals (0x140da9ff0, 0x140daa000): `_InterlockedCompareExchange(&g,0,0)` emits
`xor ecx,ecx; xor eax,eax; lock cmpxchg [rip+g],ecx; ret` (first_diff 0x8); in-image 8/8 rax=0
but globals are zero at rest (weak oracle). Note: use `long` global, not int32_t, for the
v141 interlocked intrinsic (C2664 otherwise).
Slice-4 double copy-out (0x140864870): plain `*Out = owner->field; return Out;` emits integer
`mov rax,[rcx+0x50]` (first_diff 0x0); `_mm_load_sd`/`_mm_store_sd` intrinsic form emits the
original `movsd xmm0,[rcx+0x50]; mov rax,rdx; movsd [rdx],xmm0; ret` and byte-MATCHES.

Roster-N36 (all 15 bytes): 7 MATCH at cl141 /O2 (48-byte zero via `_mm_setzero_ps`/`_mm_storeu_ps` x3
at 0x1401ee190 - struct-assign/memset probes emit stack-temp/integer stores; four signed-index pointer-array
getters at +0x408/0x418/0x428/0x438; two nested byte getters via +0x3b0 inner at +0x164/0x165).
SEMANTIC x5: copy-16B-to-+0x5b0 then tail-jmp notify 0x1412823a0 (0x14032a610, first_diff 0xb; plain oracle
faults at entry since rdx=case*0x1111, --seed-args completes rax=0 writes at 0x5b0) and relay
`mov rdx,rcx; lea rcx,[rip+0x142dace00]; jmp 0x1404bb880` (0x1404c0160, first_diff 0x6) - in-image
stop-at-callee + full-run differentials 8/8 in both modes. Three home-store getters
(0x14040bb50/0x14040bd60/0x140416320) drop the `mov [rsp+8],rcx` stores at /O2; stock oracle faults at
rip=BUF (sentinel clobber), custom stop-at-ret differential + harness 8/8.
Unicorn pitfall: in one reused Uc instance, run ALL stop-at-callee variants before any full run -
TB chaining from a full callee execution makes a later stop-at-entry (emu_start until arg and code hook
alike) sail straight through the callee entry (observed on 0x1404c0160 seed mode); reordering stops-first
restored the clean stop (rcx=0x142dace00 rdx=BUF rip=0x1404bb880). Also: this Unicorn build's
reg_read(XMM0) returns an int, so bytes(reg) silently yields b'' - mask/cast it instead.

Slice-8 (all 14 bytes): sized-Release tail jmps 0x14157b310/0x1415a99d0/0x1416ab080 -> 0x1404665b0 relocation-only (first_diff 0xa), SEMANTIC in-image stop-at-callee 8/8. Global flag 0x1415ccc80 (`mov rax,[rip+slot 0x142fd0080]; cmp [rax],0; setne`) SEMANTIC seeded-pointer 8/8 (slot patched to BUF+0x40, case ints -3..4, setne byte equal). Entry fragments 0x1415dcd70/0x1415e2f30 (`mov rcx,[rcx+8]; test; jne cont; ret`) recorded failed: continuation bodies are separate large blocks (0x140e81cd0/0x140e81d90), fragment alone not verified (harness UC_ERR_EXCEPTION). Call-frame wrapper 0x1415a6120 (`sub rsp,0x28; call; add; ret`) failed: cl141 forwarding collapses to tail jmp (5B, first_diff 0x0). Null-guarded getters 0x141590200/0x1416ae1d0 byte-MATCH only in fallthrough-load form (`result=0; if(p) result=p->f; return result`), early-return form emits jne+1 layout (first_diff 0x6/0x7).

Slice-11 (all 15 bytes, verified byte MATCH at cl141 /Od): home-store getters
0x141caa100 (byte +0x34), 0x141cad690 (byte +0x5a), 0x141cad6a0 (byte +0x59),
0x141cb2c90 (ptr +0x18), 0x141cc27a0 (byte +0x50), 0x141cfb250 (ptr +0x40),
0x141d13f20 (byte +0x3c), 0x141d251a0 (byte +0x58); shifts 0x141d120d0
((v>>8)&0xf), 0x141d12650 ((v>>8)&0x1f); adjust 0x141d16880 (Self+0x28);
0x141d23f30 signed >>32 (sar 48c1f820; unsigned form emits shr 48c1e820,
first_diff 0xc). /O2 drops home stores for all. Stock oracle faults on all
(home store overwrites sentinel; UC_ERR_READ/FETCH_UNMAPPED rip 0x200000000).

Roster-N46 (all 16 bytes): 7 byte MATCH (incl. first-qword memset form at
0x140d22640: `std::memset(&Self->PointerField,0,sizeof)` emits xor+mov where a
plain nullptr store emits an 8-byte imm store, 18B; sibling 0x140d550a0 matches
plain because the xor'd reg is reused). SEMANTIC x5: tail adapter 0x140e627a0
(jmp rel32 only, first_diff 0xc, stop-at-callee 8/8); three byte-setters
0x14104d650/d660/d670 where orig stores the self byte BEFORE loading the inner
pointer but cl141 always hoists the load (direct/local/inverted forms probed;
disjoint fields, in-image differential 8/8 varied cases); 0x140d151d0
(`sub rsp,0x18; mov [rsp],0; add rsp,0x18; ret`) drops its dead stack-local
zero at /O2 (ret 0) - /Od no-arg local matches exactly, verified SEMANTIC on
rax/rsp/buffer fields with the dead [rsp-0x18] slot disclosed.

Roster-N51 (all 17 bytes): byte MATCH x5 at cl141 /O2 (bool pair/state
getters 0x140809cd0/0x14094b0b0; flag setters 0x1409a0a40@+0x84/0x1409d5540@+0x204
match only in `int Value=Enabled; if (Enabled) Value=0x10; store` form -
`Enabled?0x10:Enabled` emits cmovne edx,eax, `Enabled!=0?...:0` emits neg/and) and
dead-store 0x14083d4e0 MATCH at /Od. SEMANTIC x7 by in-image patched-cand
differential (fresh Uc, cand at 0x144000000, rel32 types patched): lea-global
0x140997700 (first_diff 0x8, 6/6 rax fallback/global 0x142eff148); 5-arg tail
adapters 0x140bfda20/40 (first_diff 0xd - the 5th stack arg is what makes cl141
reserve r10 as temp instead of rax; stop-at-callee 8/8 incl arg5 at [rsp+0x28]);
call-frame wrappers 0x1408284a0/c0 (cand collapses to 8B tail jmp, stop-at-callee
8/8 regs, rsp_delta -0x30 inherent); entry fragments 0x14091ba10 (full
differential 6/6 writes+rax incl null case) and 0x14091f360 (hook-skip call
sequence 5/5, temp addr normalised, void rax excluded).

Roster-N56 (all 17 bytes): 8 byte MATCH at cl141 /O2 (incl. null-guarded nested getter
0x1416e2d00 in fallthrough-load form, struct-assign copy 0x1419f3030 movups+movsd).
SEMANTIC x2 relocation-only ff15 wrappers (first_diff 0x6, identical-in-order=5):
0x141b46d00 calls delay-load slot 0x142da47f8 (PhysX Foundation::incRefCount, UE4.21
PsFoundation.cpp:186) then returns true; 0x141bcbf60 returns *__timezone() via IAT
0x141ea3890 - needs explicit `extern "C" __declspec(dllimport) long* __timezone();`
(plain <time.h> form emits direct e8 call, 16B). Stock oracle crashes both
(UC_ERR_FETCH_UNMAPPED in delay-load/IAT path); in-image differential with slot
patched to a ret/value stub, cand patched to same slot, fresh Uc per run: 8/8.
Failed honest (codegen-only, differential 8/8 but not relocation-only): 0x141712e30
bool flags test - orig movzx edx/and dl/cmp dl (17B), all 6 cl141 /O2 forms emit
movzx eax/and al/cmp al (15B), first_diff 0x2; 0x1419cc920 mode/flags setter - orig
register load/and/or/store (17B), all 6 forms RMW-folded by cl141 (13B), first_diff 0x0.
Void-rax exclusion applied for cc920 (orig rax=Flags, cand RMW leaves rax untouched;
full 0x800 buffer compared equal).

Slice-14 (all 16 bytes): 10 byte MATCH at cl141 (4 at /Od home-store, 6 at /O2). New forms: double getter 0x141c72500 (`movsd xmm0,[rcx+8]` via double field, /Od); 3-arg void home 0x141ca2ac0 (unused Self/Other/Value, r8d home store first at /Od); mask 0x141d12050 matches only as `long long F(unsigned int)` (emits `mov eax,eax` 8bc0 at 0xd, unsigned-int return lacks it); bits 0x141d23e30 matches only as `F(long long)` returning `(int)>>8 &3` (qword home store 4889, dword load, sar). Null getters 0x141dd8bf0/0x141de09e0 match in early-return form at /O2 (jne layout, contrary to slice-8 fallthrough form). Failed honest: 0x141df9dc0 AdvanceLink (orig mov rdx,[rax+0x10] vs cl141 mov rax,[rax+8] field offset confusion - 6 forms probed, first_diff 0xa); 0x141dfe950 entry fragment (cmp [rcx+0x448],2; je cont; mov al,1; ret - socket body beyond 16B pool size, like slice-8 entry fragments).

Slice-13 (all 16 bytes, reused decompile.log 12/12, re-linted/rebuilt/re-differentialed fresh):
8 byte MATCH at cl141 (7 at /O2, 0x141c082f0 ReturnSecondArg only at /Od home-store form;
0x1416e2cf0 fallthrough-load null form, 0x141aa5910 early-return null form - polarity decides layout).
4 SEMANTIC relocation-only: 0x141703d90 call rel32 (0x5), 0x141706f40 jmp rel32 (0x9),
0x141b0f6e0 jmp rel32 (0xd, target is next instruction), 0x141bc5a40 call rel32 at /Od (0x7;
/O2 collapses to 7B tail jmp). In-image stop-at-callee differential 8/8 each; stock oracle
UC_ERR_READ_UNMAPPED in callees as expected (0x141706f40 case0 rax=0, 0x141b0f6e0 case0 rax=4294967290).
- Slice-12 (all 16B): 6 byte MATCH at cl141 /O2, 6 SEMANTIC. New: GetPtrAt60 (0x14158cb50) matches only with embedded array at +0x60 (`mov rax,rcx; mov rax,[rax+rdx*8+0x60]`, first_diff 0x2 for pointer-field form); pointer-end do-while Fill32 (0x1415bcef0) is semantic 8/8 vs orig inc-counter loop (cl141 unrolls indexed forms, first_diff 0x0); call ReturnTrue wrappers (0x1413088c0/0x141587e90/0x1415c39a0) in-image stop-at-callee 8/8, first_diff 0x5.
- Slice-20 (all 18 bytes): 9 byte MATCH at cl141 /O2, 1 SEMANTIC (0x141e35340 mode-0x40 tail-jmp to 0x141e321b0, in-image stop-at-callee 8/8 rcx_off 0x520). New forms: null int getters 0x141df4240/4310/44b0/44d0 match only as `int Result; if(Self) Result=Field; else Result=0; return Result;` as long long (early-return and ternary omit cdqe at 0xf). Failed honest: 0x141dd8bc0 band bool (cl141 lea-fuses sub 95000, orig xor/add/seta - 5 forms tried); 0x141e39b50 entry fragment (guard cmp/jge/jmp head, large body beyond 18B pool).
Slice-21 (18-19B, C:\dds-root\dds-decomp\subagents\handoff\slice-21\results.csv): 3 byte MATCH (ClearField08 /Od, SetByte100ThroughField208 /O2, ClampNextIndex /O2 `Value<Limit?Value+1:Value` form emits mov edx/cmp/cmovge exactly); 8 SEMANTIC relocation/entry differentials 8/8 (guard 0x141e39b70 cmp+jge/jmp entry with jl-polarity cand, WinMainCRTStartup library call+jmp, 5th-arg-byte wrapper 0x140278fa0 forwarding 4 reg args, SumFields entry 0x14031a890, /Od home-call 0x14041e4d0 with disclosed mov rcx reload, tail 0x140420050, sete frame 0x1404e9e10, vtable-set+tail 0x140520b40). Failed honest: ReturnInfFloat 0x141e3de30 (pcmpeqd/pxor/pslld/divss - every cl141 form adds a movdqu/movdqa load prefix, first_diff 0x0).
Roster-N80 (all 20 bytes): 3 byte MATCH at cl141 /O2 (null-guarded nested int getter 0x1412d5de0 in fallthrough-load form, virtual slot +0x10 `==0` predicate 0x1415ab660, pointer fallback +0x358/+0x658 0x1415b1d40). 8 SEMANTIC relocation-only (guarded int/byte setters tail-jmp notify 0x1412823a0 first_diff 0xf - operand order decides: `Field==Value` for +0x384/+0x580/+0x29c, `Value==Field` for +0x260; global inc-store 0x1413133f0 to 0x142bf62d0 first_diff 0x2; init-call+finalize-tail 0x141385940 first_diff 0x5; helper-on-+0x8-return-true 0x1414bdc80/0x1414fcd30 first_diff 0x9) by patched-cand hook-skip differentials 8/8. Stock oracle completes through the real notify callee for the setters (all prefixed cases rax/writes recorded). SetField584 (0x14130e110) keeps a call frame in orig but cl141 /O2 always tail-collapses it (plain/variadic/member/local-guard probes; local-guard adds a dtor call) - SEMANTIC via hook-skip 8/8 (rsp_delta -0x30 vs 0 disclosed) plus full-run through real notify 8/8 rax/xmm0/writes equal.
Roster-N83 (all 20 bytes): 7 MATCH at cl141 (3 /O2: fallthrough double-deref +0x100 0x141ac7250 incl. duplicate ret, r9 virtual slot +0x18 bool 0x141b58e90, pair-stride16 slot0 tail 0x141b5f610; 4 /Od home-store: -1/1 int constants 0x141c59010/0x141c8c4f0, signed sar bits4..6 0x141c9eb80, void 4-arg 0x141cb0eb0). 5 SEMANTIC relocation-only: two null-forward jmp rel32 to +0x170 getter / alloca-reserve vtable thunk (0x141b03ee0/0x141b03f00, stop-at-callee 8/8); conditional _lock_file/_unlock_file IAT tail jmps at +0x80 (0x141b23f00/0x141b23fa0, slot->ret stub both runs 8/8, slots resolved from PE imports 0x141ea3308/0x141ea3310); call-prepare + global-int getter 0x141bd4eb0 (stop-at-callee 8/8 plus handler->ret + seeded global 0x1430165c8 full run 8/8). Note the 48 ff25 lock jmp is 7 bytes (REX.W), so disp32 starts at +0xf and rip is addr+19.
Roster-N84 (20-21B): 5 byte MATCH at cl141 (2 /O2: guarded pair setter +0x88/+0x8c 0x141db1e70, null masked getter 0x141de6db0; 3 /Od home-store: sar bits28/48 + and eax masks 0x141d23a00/0x141d23f10 match only as `(int)(Value>>n) & mask` - plain form emits `and rax` 1B longer, empty 4-arg stub 0x141d59560). 7 SEMANTIC by COFF-reloc-patched in-image differentials 8/8: DBL_MAX global getter 0x141d575c0 (reloc 0xf, /Od); store+longjmp 0x141d61ce0 (call 0x10 to VCRUNTIME thunk 0x141e3e380, stop-at-entry; cand section has trailing cc pad after noreturn call); range tail 0x141db2c20 (jmp 0xf, helper takes field as 3rd arg); classify+dispatch 0x141db4170 (call/jmp 0x5, real classifier run to stop); global-block tail 0x1400972b0 (cl141 movsx-before-lea reorder vs orig, first_diff 0x0, stop-at-helper regs equal); singleton init 0x1400d61e0 (call/store 0x5, hook-skip getter); TlsAlloc init 0x1400dcf00 (ff15/store 0x6, IAT slot patched to seed stub). Stock oracle: home-store sentinel faults, longjmp/IAT/alloc crashes as expected.
Roster-N87 (all 21B): 3 byte MATCH at cl141 /O2 (null-guarded key equality 0x14070f550 as `Other != nullptr && Self->Key == Other->Key`; pair copy from +0xb0/+0xb8 0x140904c60; memset-init 0x1408950a0 matches only as `memset(Out,0,0x14); Out->Value=Value; return Out;` - plain field stores reorder the movsd store first, first_diff 0x2, in 10+ probed forms incl. member/constructor/by-value/intrinsic). 9 SEMANTIC relocation-only by in-image patched-cand differentials 8/8 (fresh Uc per run, cand at 0x144000000, first callee stubbed in emulator with a `mov rax,imm64; ret` patch at its entry, stop at tail target): five call-frame singleton wrappers (first_diff 0x5, instructions identical-in-order=5), global-byte getter 0x140603480 (seeded byte at 0x142eeb9a0 per case), range guard 0x140739330 (seed Low=0x2000/High=0x6000 -> handler cases 0,1,6,7 and return 2-5), word getter 0x1407fa110 (stub returns BUF), lookup predicate 0x1409ae870 (stub returns case-3, setns outcomes both polarities). Stock oracle crashes UC_ERR_READ_UNMAPPED in the first callee for the wrappers/global/word getter.
Roster-OR1 (0x1400c8370, 100B): MSVC dynamic initializer (`.text$di` section, extract that section - the obj also has .text$mn ctor/Get helpers) for UE4.21 LaunchEngineLoop.cpp:225-231 `static FAutoConsoleVariableRef CVarUseDisregardForGCOnDedicatedServers(gc.Use..., GUse...=1, help, ECVF_Default)`. Faithful static-object reconstruction at cl141 /O2 emits the identical 100B/instruction sequence (18/18, first_diff 0x7, diffs exactly the 11 COFF reloc fields: Singleton x2, SetupSingleton call, Help/Name wide strings, GUse var, CVar+8 Target, CVar, vtable, `??__F` dtor for atexit, atexit jmp). Quirk: MSVC reverses each virtual overload group in the vtable, so UE4.21 declaration order RegisterRef(int,float,bool) lands int-ref at slot +0x28 (bool +0x18, float +0x20) - declaring the group in observed-slot order instead emits call [rax+0x18]. Verified SEMANTIC 8/8 by in-image differential: cand patched via COFF relocs to orig VAs at 0x150000000, SetupSingleton hooked (seeds fake singleton; hits 1 null / 0 preset), register call via fake vtable+0x28 `mov rax,imm64;ret` stub (args rcx=fake rdx=Name r8=&GUse r9=Help arg5=0 captured), stop at atexit 0x141e39904 (rax=vtable rcx=dtor); excluded only the register-call return-address qword in the stack window. Stock oracle crashes UC_ERR_READ_UNMAPPED rip 0x1404f6a8b in real SetupSingleton.
