#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: IMAGE_LOAD_CONFIG_DIRECTORY64  (source: ghidra; super index: null; reflection properties: 49)

struct FStructName;  // placeholder: struct name not in reflection record

struct IMAGE_LOAD_CONFIG_DIRECTORY64_Props {
    void* Size[4];  // unmapped type: dword
    void* TimeDateStamp[4];  // unmapped type: dword
    void* MajorVersion[2];  // unmapped type: word
    void* MinorVersion[2];  // unmapped type: word
    void* GlobalFlagsClear[4];  // unmapped type: dword
    void* GlobalFlagsSet[4];  // unmapped type: dword
    void* CriticalSectionDefaultTimeout[4];  // unmapped type: dword
    void* DeCommitFreeBlockThreshold[8];  // unmapped type: qword
    void* DeCommitTotalFreeThreshold[8];  // unmapped type: qword
    void* LockPrefixTable[8];  // unmapped type: Pointer
    void* MaximumAllocationSize[8];  // unmapped type: qword
    void* VirtualMemoryThreshold[8];  // unmapped type: qword
    void* ProcessAffinityMask[8];  // unmapped type: qword
    void* ProcessHeapFlags[4];  // unmapped type: dword
    void* CsdVersion[2];  // unmapped type: word
    void* DependentLoadFlags[2];  // unmapped type: word
    void* EditList[8];  // unmapped type: Pointer
    void* SecurityCookie[8];  // unmapped type: Pointer
    void* SEHandlerTable[8];  // unmapped type: Pointer
    void* SEHandlerCount[8];  // unmapped type: qword
    void* GuardCFCCheckFunctionPointer[8];  // unmapped type: Pointer
    void* GuardCFDispatchFunctionPointer[8];  // unmapped type: Pointer
    void* GuardCFFunctionTable[8];  // unmapped type: Pointer
    void* GuardCFFunctionCount[8];  // unmapped type: qword
    void* GuardFlags[4];  // unmapped type: Enum
    FStructName CodeIntegrity[12];  // Struct name not in reflection record
    void* GuardAddressTakenIatEntryTable[8];  // unmapped type: Pointer
    void* GuardAddressTakenIatEntryCount[8];  // unmapped type: qword
    void* GuardLongJumpTargetTable[8];  // unmapped type: Pointer
    void* GuardLongJumpTargetCount[8];  // unmapped type: qword
    void* DynamicValueRelocTable[8];  // unmapped type: Pointer
    void* CHPEMetadataPointer[8];  // unmapped type: Pointer
    void* GuardRFFailureRoutine[8];  // unmapped type: Pointer
    void* GuardRFFailureRoutineFunctionPointer[8];  // unmapped type: Pointer
    void* DynamicValueRelocTableOffset[4];  // unmapped type: dword
    void* DynamicValueRelocTableSection[2];  // unmapped type: word
    void* Reserved2[2];  // unmapped type: word
    void* GuardRFVerifyStackPointerFunctionPointer[8];  // unmapped type: Pointer
    void* HotPatchTableOffset[4];  // unmapped type: dword
    void* Reserved3[4];  // unmapped type: dword
    void* EnclaveConfigurationPointer[8];  // unmapped type: Pointer
    void* VolatileMetadataPointer[8];  // unmapped type: Pointer
    void* GuardEHContinuationTable[8];  // unmapped type: Pointer
    void* GuardEHContinuationCount[8];  // unmapped type: qword
    void* GuardXFGCheckFunctionPointer[8];  // unmapped type: Pointer
    void* GuardXFGDispatchFunctionPointer[8];  // unmapped type: Pointer
    void* GuardXFGTableDispatchFunctionPointer[8];  // unmapped type: Pointer
    void* CastGuardOsDeterminedFailureMode[8];  // unmapped type: Pointer
    void* GuardMemcpyFunctionPointer[8];  // unmapped type: Pointer
};
