// address: 0x14045dd40
// name: ??0FWorldContexts@@QEAA@AEBU0@@Z
// uses: FMemory_Malloc = 0x1404f6660
// uses: ??0FWorldContext@@QEAA@AEBU0@@Z = 0x140463850
// uses: Unknown_140246960 = 0x140246960
#include "core.h"

void* FMemory_Malloc(uint64 size, uint32 alignment);
void Unknown_140246960(void* list, int32 prevNum);

struct FWorldContext
{
    uint8 unknown_000[0x298];

    FWorldContext(const FWorldContext& other);
    static __forceinline void* operator new(size_t size) throw() { return FMemory_Malloc(size, 0); }
};

struct FContextArray : TArray<FWorldContext*>
{
    __forceinline FContextArray() { Data = nullptr; Num = 0; Max = 0; }
    __forceinline void Add(FWorldContext* item)
    {
        const int32 index = Num;
        if (++Num > Max)
            Unknown_140246960(this, index);
        Data[index] = item;
    }
};

struct FContextIterator
{
    FWorldContext* const* Item;
    __forceinline FContextIterator(FWorldContext* const* item) : Item(item) {}
    __forceinline const FWorldContext& operator*() const { return **Item; }
    __forceinline FContextIterator& operator++() { ++Item; return *this; }
    __forceinline bool operator!=(const FContextIterator& other) const { return Item != other.Item; }
};

struct FWorldContexts : FContextArray
{
    FWorldContexts(const FWorldContexts& other);
};

static __forceinline FContextIterator begin(const FWorldContexts& list) { return FContextIterator(list.Data); }
static __forceinline FContextIterator end(const FWorldContexts& list) { return FContextIterator(list.Data + list.Num); }

FWorldContexts::FWorldContexts(const FWorldContexts& other)
{
    for (const FWorldContext& context : other)
        Add(new FWorldContext(context));
}
