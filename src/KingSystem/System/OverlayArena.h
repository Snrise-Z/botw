#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace res {
class ResourceUnit;
}
namespace util {
class DualHeap;
}

class OverlayArena {
public:
    struct InitArg {
        bool set_flag_1 = false;
        bool set_flag_8 = false;
        bool use_best_fit_alloc_mode = false;
        u8 _3 = false;
        bool set_flag_10 = true;
        bool set_flag_20 = false;
        // Written by callers but never read back; kept for layout compatibility.
        u8 mReserved = 1;
        u32 alignment = 8;
        u32 size = 0;
        f32 min_free_percentage = 0.0;
        sead::Heap* heap = nullptr;
        sead::Heap* heap2 = nullptr;
        sead::SafeString name;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x38);

    OverlayArena();
    virtual ~OverlayArena();

    bool init(const InitArg& arg);
    void stubbed();
    void updateFlag8(bool on);

    void clearUnits();
    void addUnit(res::ResourceUnit* unit);
    s32 clearCaches(s32 count, bool delete_immediately);
    bool isFlag1Set() const;
    bool hasNoUnits() const;
    s32 getNumUnits() const;

    void destroy();

    bool isFlag10Set() const;
    bool isFlag8Set() const;

    /// Checks whether this arena is running out of memory.
    /// This will also update the panic blood moon reason for the ProductReporter if needed.
    /// @return whether the arena is running OOM.
    bool checkIsOom() const;

    util::DualHeap* makeDualHeap(u32 size, const sead::SafeString& name,
                                 sead::Heap::HeapDirection direction, res::ResourceUnit* unit,
                                 bool /*unused*/);

    /// Returns whether the arena's heap has a free block large enough to hold a resource of the
    /// given size when it is relocated below `heap` by defragmentation.
    bool isFreeBlockAvailable(sead::Heap* heap, u32 size);
    /// Returns whether the arena's heap can be defragmented to make room for `size`.
    bool isDefragmentationPossible(sead::Heap* heap, u32 size);

    void addSize(s32 size);
    void addSize2(s32 size);

    /// Argument for calculateHeapSizeStuff(). TODO: name the two fields.
    struct HeapSizeArg {
        u8 _0;
        u64 _8;
    };

    /// Reorganizes the arena's resource data to reduce memory fragmentation.
    void defragMemoryStuff(u8* buffer, u32 size, s32* progress);
    void calculateHeapSizeStuff(const HeapSizeArg& arg);

    sead::Heap* getHeap() const { return mHeap; }
    sead::Heap* getHeap2() const { return mHeap2; }
    static constexpr size_t getListNodeOffset() { return offsetof(OverlayArena, mListNode); }

private:
    friend class OverlayArenaSystem;

    enum class Flag : u8 {
        // Set for overlay arenas, which are excluded from the resource manager's cache
        // clearing and memory defragmentation passes.
        IsOverlay = 0x1,
        // Set whenever a unit is added to the arena; cleared once the units have been sorted.
        NeedsUnitSort = 0x2,
        // Set when the arena is mutated (a heap is created).
        Modified = 0x4,
        // Set for arenas the resource manager processes every frame.
        IsActive = 0x8,
        // Set for arenas whose out-of-memory state should be reported.
        ReportsOom = 0x10,
        // Selects the alternate heap usage calculation in calculateHeapSizeStuff().
        UseRawHeapSize = 0x20,
    };

    void setBloodyMoonReasonForOom_() const;

    /// Frees cached resource units until the amount freed by clearing a unit's cache reaches
    /// @a size, so that a heap can be created in the reclaimed space.
    bool freeCachedUnits(u32 size);

    sead::ListNode mListNode;
    sead::TypedBitFlag<Flag> mFlags = [] {
        decltype(mFlags) flags;
        flags.set(Flag::NeedsUnitSort);
        flags.set(Flag::Modified);
        return flags;
    }();
    sead::ExpHeap* mHeap = nullptr;
    f32 mMinFreePercentage = 0.0;
    sead::Heap* mHeap2 = nullptr;
    sead::OffsetList<res::ResourceUnit> mUnits;
    /// Units whose cached resource may be evicted when the arena runs out of memory.
    sead::OffsetList<res::ResourceUnit> mCachedUnits;
    sead::CriticalSection mCS;
    size_t mUsage2 = 0;
    size_t mCurrentUnit = 0;
    s32 mSize = 0;
    s32 mUsage1 = 0;
    u32 mHeapFreeSize = 0;
    u32 _c4 = 0;
    u32 mUsedHeapSize = 0;
    u32 mAvailableHeapSize = 0;
    u32 mHeapSize = 0;
    sead::SafeString mHeapName;
    f32 mUsagePercentage = 0.0;
    StringBoard mStringBoard;
    u8 _f8 = 0;
};
KSYS_CHECK_SIZE_NX150(OverlayArena, 0x100);

}  // namespace ksys
