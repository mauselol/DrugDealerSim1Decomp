#include <cstdint>

// src: reasoned from original.asm 0x140332510 (48 bytes)
// Flags: /O2 /GS-
// Virtual call at [rax+0x870] = slot 270 (0x870/8)

class Iface {
public:
    virtual uint64_t v0() = 0;   virtual uint64_t v1() = 0;   virtual uint64_t v2() = 0;   virtual uint64_t v3() = 0;
    virtual uint64_t v4() = 0;   virtual uint64_t v5() = 0;   virtual uint64_t v6() = 0;   virtual uint64_t v7() = 0;
    virtual uint64_t v8() = 0;   virtual uint64_t v9() = 0;   virtual uint64_t v10() = 0;  virtual uint64_t v11() = 0;
    virtual uint64_t v12() = 0;  virtual uint64_t v13() = 0;  virtual uint64_t v14() = 0;  virtual uint64_t v15() = 0;
    virtual uint64_t v16() = 0;  virtual uint64_t v17() = 0;  virtual uint64_t v18() = 0;  virtual uint64_t v19() = 0;
    virtual uint64_t v20() = 0;  virtual uint64_t v21() = 0;  virtual uint64_t v22() = 0;  virtual uint64_t v23() = 0;
    virtual uint64_t v24() = 0;  virtual uint64_t v25() = 0;  virtual uint64_t v26() = 0;  virtual uint64_t v27() = 0;
    virtual uint64_t v28() = 0;  virtual uint64_t v29() = 0;  virtual uint64_t v30() = 0;  virtual uint64_t v31() = 0;
    virtual uint64_t v32() = 0;  virtual uint64_t v33() = 0;  virtual uint64_t v34() = 0;  virtual uint64_t v35() = 0;
    virtual uint64_t v36() = 0;  virtual uint64_t v37() = 0;  virtual uint64_t v38() = 0;  virtual uint64_t v39() = 0;
    virtual uint64_t v40() = 0;  virtual uint64_t v41() = 0;  virtual uint64_t v42() = 0;  virtual uint64_t v43() = 0;
    virtual uint64_t v44() = 0;  virtual uint64_t v45() = 0;  virtual uint64_t v46() = 0;  virtual uint64_t v47() = 0;
    virtual uint64_t v48() = 0;  virtual uint64_t v49() = 0;  virtual uint64_t v50() = 0;  virtual uint64_t v51() = 0;
    virtual uint64_t v52() = 0;  virtual uint64_t v53() = 0;  virtual uint64_t v54() = 0;  virtual uint64_t v55() = 0;
    virtual uint64_t v56() = 0;  virtual uint64_t v57() = 0;  virtual uint64_t v58() = 0;  virtual uint64_t v59() = 0;
    virtual uint64_t v60() = 0;  virtual uint64_t v61() = 0;  virtual uint64_t v62() = 0;  virtual uint64_t v63() = 0;
    virtual uint64_t v64() = 0;  virtual uint64_t v65() = 0;  virtual uint64_t v66() = 0;  virtual uint64_t v67() = 0;
    virtual uint64_t v68() = 0;  virtual uint64_t v69() = 0;  virtual uint64_t v70() = 0;  virtual uint64_t v71() = 0;
    virtual uint64_t v72() = 0;  virtual uint64_t v73() = 0;  virtual uint64_t v74() = 0;  virtual uint64_t v75() = 0;
    virtual uint64_t v76() = 0;  virtual uint64_t v77() = 0;  virtual uint64_t v78() = 0;  virtual uint64_t v79() = 0;
    virtual uint64_t v80() = 0;  virtual uint64_t v81() = 0;  virtual uint64_t v82() = 0;  virtual uint64_t v83() = 0;
    virtual uint64_t v84() = 0;  virtual uint64_t v85() = 0;  virtual uint64_t v86() = 0;  virtual uint64_t v87() = 0;
    virtual uint64_t v88() = 0;  virtual uint64_t v89() = 0;  virtual uint64_t v90() = 0;  virtual uint64_t v91() = 0;
    virtual uint64_t v92() = 0;  virtual uint64_t v93() = 0;  virtual uint64_t v94() = 0;  virtual uint64_t v95() = 0;
    virtual uint64_t v96() = 0;  virtual uint64_t v97() = 0;  virtual uint64_t v98() = 0;  virtual uint64_t v99() = 0;
    virtual uint64_t v100() = 0; virtual uint64_t v101() = 0; virtual uint64_t v102() = 0; virtual uint64_t v103() = 0;
    virtual uint64_t v104() = 0; virtual uint64_t v105() = 0; virtual uint64_t v106() = 0; virtual uint64_t v107() = 0;
    virtual uint64_t v108() = 0; virtual uint64_t v109() = 0; virtual uint64_t v110() = 0; virtual uint64_t v111() = 0;
    virtual uint64_t v112() = 0; virtual uint64_t v113() = 0; virtual uint64_t v114() = 0; virtual uint64_t v115() = 0;
    virtual uint64_t v116() = 0; virtual uint64_t v117() = 0; virtual uint64_t v118() = 0; virtual uint64_t v119() = 0;
    virtual uint64_t v120() = 0; virtual uint64_t v121() = 0; virtual uint64_t v122() = 0; virtual uint64_t v123() = 0;
    virtual uint64_t v124() = 0; virtual uint64_t v125() = 0; virtual uint64_t v126() = 0; virtual uint64_t v127() = 0;
    virtual uint64_t v128() = 0; virtual uint64_t v129() = 0; virtual uint64_t v130() = 0; virtual uint64_t v131() = 0;
    virtual uint64_t v132() = 0; virtual uint64_t v133() = 0; virtual uint64_t v134() = 0; virtual uint64_t v135() = 0;
    virtual uint64_t v136() = 0; virtual uint64_t v137() = 0; virtual uint64_t v138() = 0; virtual uint64_t v139() = 0;
    virtual uint64_t v140() = 0; virtual uint64_t v141() = 0; virtual uint64_t v142() = 0; virtual uint64_t v143() = 0;
    virtual uint64_t v144() = 0; virtual uint64_t v145() = 0; virtual uint64_t v146() = 0; virtual uint64_t v147() = 0;
    virtual uint64_t v148() = 0; virtual uint64_t v149() = 0; virtual uint64_t v150() = 0; virtual uint64_t v151() = 0;
    virtual uint64_t v152() = 0; virtual uint64_t v153() = 0; virtual uint64_t v154() = 0; virtual uint64_t v155() = 0;
    virtual uint64_t v156() = 0; virtual uint64_t v157() = 0; virtual uint64_t v158() = 0; virtual uint64_t v159() = 0;
    virtual uint64_t v160() = 0; virtual uint64_t v161() = 0; virtual uint64_t v162() = 0; virtual uint64_t v163() = 0;
    virtual uint64_t v164() = 0; virtual uint64_t v165() = 0; virtual uint64_t v166() = 0; virtual uint64_t v167() = 0;
    virtual uint64_t v168() = 0; virtual uint64_t v169() = 0; virtual uint64_t v170() = 0; virtual uint64_t v171() = 0;
    virtual uint64_t v172() = 0; virtual uint64_t v173() = 0; virtual uint64_t v174() = 0; virtual uint64_t v175() = 0;
    virtual uint64_t v176() = 0; virtual uint64_t v177() = 0; virtual uint64_t v178() = 0; virtual uint64_t v179() = 0;
    virtual uint64_t v180() = 0; virtual uint64_t v181() = 0; virtual uint64_t v182() = 0; virtual uint64_t v183() = 0;
    virtual uint64_t v184() = 0; virtual uint64_t v185() = 0; virtual uint64_t v186() = 0; virtual uint64_t v187() = 0;
    virtual uint64_t v188() = 0; virtual uint64_t v189() = 0; virtual uint64_t v190() = 0; virtual uint64_t v191() = 0;
    virtual uint64_t v192() = 0; virtual uint64_t v193() = 0; virtual uint64_t v194() = 0; virtual uint64_t v195() = 0;
    virtual uint64_t v196() = 0; virtual uint64_t v197() = 0; virtual uint64_t v198() = 0; virtual uint64_t v199() = 0;
    virtual uint64_t v200() = 0; virtual uint64_t v201() = 0; virtual uint64_t v202() = 0; virtual uint64_t v203() = 0;
    virtual uint64_t v204() = 0; virtual uint64_t v205() = 0; virtual uint64_t v206() = 0; virtual uint64_t v207() = 0;
    virtual uint64_t v208() = 0; virtual uint64_t v209() = 0; virtual uint64_t v210() = 0; virtual uint64_t v211() = 0;
    virtual uint64_t v212() = 0; virtual uint64_t v213() = 0; virtual uint64_t v214() = 0; virtual uint64_t v215() = 0;
    virtual uint64_t v216() = 0; virtual uint64_t v217() = 0; virtual uint64_t v218() = 0; virtual uint64_t v219() = 0;
    virtual uint64_t v220() = 0; virtual uint64_t v221() = 0; virtual uint64_t v222() = 0; virtual uint64_t v223() = 0;
    virtual uint64_t v224() = 0; virtual uint64_t v225() = 0; virtual uint64_t v226() = 0; virtual uint64_t v227() = 0;
    virtual uint64_t v228() = 0; virtual uint64_t v229() = 0; virtual uint64_t v230() = 0; virtual uint64_t v231() = 0;
    virtual uint64_t v232() = 0; virtual uint64_t v233() = 0; virtual uint64_t v234() = 0; virtual uint64_t v235() = 0;
    virtual uint64_t v236() = 0; virtual uint64_t v237() = 0; virtual uint64_t v238() = 0; virtual uint64_t v239() = 0;
    virtual uint64_t v240() = 0; virtual uint64_t v241() = 0; virtual uint64_t v242() = 0; virtual uint64_t v243() = 0;
    virtual uint64_t v244() = 0; virtual uint64_t v245() = 0; virtual uint64_t v246() = 0; virtual uint64_t v247() = 0;
    virtual uint64_t v248() = 0; virtual uint64_t v249() = 0; virtual uint64_t v250() = 0; virtual uint64_t v251() = 0;
    virtual uint64_t v252() = 0; virtual uint64_t v253() = 0; virtual uint64_t v254() = 0; virtual uint64_t v255() = 0;
    virtual uint64_t v256() = 0; virtual uint64_t v257() = 0; virtual uint64_t v258() = 0; virtual uint64_t v259() = 0;
    virtual uint64_t v260() = 0; virtual uint64_t v261() = 0; virtual uint64_t v262() = 0; virtual uint64_t v263() = 0;
    virtual uint64_t v264() = 0; virtual uint64_t v265() = 0; virtual uint64_t v266() = 0; virtual uint64_t v267() = 0;
    virtual uint64_t v268() = 0; virtual uint64_t v269() = 0; virtual uint64_t v270() = 0;
    // Q14: vtable skeleton to match virtual call at offset 0x870 (slot 270)
};

// src: original.asm - rcx=this, rdx=param1 (struct with uint64_t at +0x20), r8=param2 (uint64_t* out)
// src: function name from pack.json signature
struct CounterBlock {
    uint64_t pad[4];      // +0x00..0x1f
    uint64_t counter;     // +0x20
};

extern "C" void AdjustCounterAndCallV270(Iface* thisptr, void* counter_struct, uint64_t* out) {
    CounterBlock* block = (CounterBlock*)counter_struct;
    uint64_t* counter = &block->counter;  // src: [rdx+0x20]
    uint64_t val = *counter;                                         // mov rax, [rdx+0x20]
    *counter = val + (val != 0);                                     // xor r9d,r9d; test rax,rax; setne r9b; add r9,rax; mov [rdx+0x20],r9
    *out = thisptr->v270();                                          // mov rax,[rcx]; call [rax+0x870]; mov [rbx],rax
    // Q14: single-expression virtual call preserves call frame (no TCE to jmp)
}

// Force emission
extern "C" void (*g_force_emit)(Iface*, void*, uint64_t*) = AdjustCounterAndCallV270;
