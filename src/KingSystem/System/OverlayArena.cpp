#include "KingSystem/System/OverlayArena.h"
#include <heap/seadExpHeap.h>
#include "KingSystem/Resource/resCacheCriticalSection.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/Resource/resUnit.h"
#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/Utils/ExpHeapAccessor.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace ksys {

OverlayArena::OverlayArena() {
    mUnits.initOffset(res::ResourceUnit::getArenaUnitListNodeOffset());
    mCachedUnits.initOffset(res::ResourceUnit::getArenaUnitListNode2Offset());
}

OverlayArena::~OverlayArena() {
    destroy();
}

// NON_MATCHING: codegen only; the original interleaves the debug logging calls with the children
// list setup and loads the use-list count sign-extended, which shifts the block layout.
void OverlayArena::destroy() {
    res::stubbedLogFunction();

    if ((mHeap && util::getUseListSize(mHeap) != 0) || mUnits.size() >= 1) {
        res::stubbedLogFunction();
        res::stubbedLogFunction();
        res::stubbedLogFunction();

        for ([[maybe_unused]] auto& child : mHeap->mChildren)
            res::stubbedLogFunction();

        sead::FormatFixedSafeString<128> str(
            "↓↓↓\nUseListサイズ    = %d個\n  内訳( 子ヒープ = %d個, unit = %d個 )\n↑↑↑\n\n",
            util::getUseListSize(mHeap), mHeap->mChildren.size(), mUnits.size());
    }

    if (mFlags.isOn(Flag::IsActive) && mHeap)
        mFlags.reset(Flag::IsActive);

    res::ResourceMgrTask::instance()->removeOverlayArena(this);
    clearUnits();
    if (mHeap)
        mHeap->destroy();

    res::stubbedLogFunction();
}

// NON_MATCHING: branching at the end (csel instead of a branch)
bool OverlayArena::init(const OverlayArena::InitArg& arg) {
    if (!arg.heap) {
        res::stubbedLogFunction();
        return false;
    }

    if (arg.size == 0)
        res::stubbedLogFunction();

    mFlags.change(Flag::IsOverlay, arg.set_flag_1);

    mHeap = sead::ExpHeap::create(arg.size, arg.name, arg.heap, arg.alignment,
                                  sead::Heap::cHeapDirection_Forward, true);

    if (arg.use_best_fit_alloc_mode)
        mHeap->setAllocMode(sead::ExpHeap::AllocMode::BestFit);

    mHeapSize = mHeap->getSize();
    mAvailableHeapSize = 0;
    mHeapFreeSize = mHeap->getFreeSize();
    mHeapName = mHeap->getName();
    mUsagePercentage = 0.0;
    mUsedHeapSize = 0;
    mMinFreePercentage = arg.min_free_percentage;

    if (res::ResourceMgrTask::instance())
        res::ResourceMgrTask::instance()->insertOverlayArena(this);

    mFlags.change(Flag::UseRawHeapSize, arg.set_flag_20);
    mFlags.change(Flag::ReportsOom, arg.set_flag_10);

    struct UnusedTemp {
        sead::SafeString str;
        void* mReserved = nullptr;
    };
    [[maybe_unused]] UnusedTemp temp;
    temp.str = arg.name;

    mFlags.change(Flag::IsActive, arg.set_flag_8);

    return true;
}

void OverlayArena::stubbed() {}

void OverlayArena::updateFlag8(bool on) {
    if (on != mFlags.isOn(Flag::IsActive) && mHeap)
        mFlags.change(Flag::IsActive, on);
}

void OverlayArena::clearUnits() {
    if (!mHeap)
        return;

    res::stubbedLogFunction();
    auto lock = sead::makeScopedLock(mCS);
    for (auto& unit_ref : mUnits.robustRange()) {
        res::ResourceUnit* unit = &unit_ref;
        res::stubbedLogFunction();
        res::ResourceMgrTask::instance()->deregisterUnit(unit);
        res::ResourceMgrTask::instance()->requestClearCacheForSync(&unit, true, false);
    }
    res::stubbedLogFunction();
}

// NON_MATCHING: loop unswitching and dead code elimination; the original duplicates the unit
// drain loop for the negative count and keeps the branch for the other sign, while this build
// hoists the sign out and removes the unreachable branch.
s32 OverlayArena::clearCaches(s32 count, bool delete_immediately) {
    const auto lock = sead::makeScopedLock(mCS);
    if (count == 0)
        return 0;

    s32 num = 0;
    if (count < 0) {
        res::lockCacheCriticalSection();
        for (auto& unit : mCachedUnits.robustRange()) {
            if (unit.isNeedToIncrementRefCountSet())
                unit.removeFromCache();
            else
                mCachedUnits.erase(&unit);
        }
        res::unlockCacheCriticalSection();
    }

    while (count < 0 || num < count) {
        res::ResourceUnit* unit = mCachedUnits.popFront();
        if (!unit)
            break;

        if (count > 0) {
            while (true) {
                res::lockCacheCriticalSection();
                if (unit->isNeedToIncrementRefCountSet())
                    break;
                res::unlockCacheCriticalSection();
                unit = mCachedUnits.popFront();
                if (!unit)
                    break;
            }
            if (!unit)
                break;

            unit->removeFromCache();
            res::unlockCacheCriticalSection();
        }

        res::ResourceMgrTask::instance()->deregisterUnit(unit);
        mCurrentUnit = 0;
        res::ResourceMgrTask::instance()->requestClearCacheForSync(&unit, true, delete_immediately);
        num++;
    }

    return num;
}

void OverlayArena::setBloodyMoonReasonForOom_() const {
    if (!PlayReportMgr::instance() || !PlayReportMgr::instance()->getReporter())
        return;

    PanicReason reason;
    if (mHeap->getName() == "ForResourceS")
        reason = PanicReason::ResourceSHeapFull;
    else if (mHeap->getName() == "ForResourceL")
        reason = PanicReason::ResourceLHeapFull;
    else if (mHeap->getName() == "Audio")
        reason = PanicReason::AudioHeapFull;
    else
        return;

    PlayReportMgr::instance()->getReporter()->addPanicReason(reason);
}

bool OverlayArena::isFlag1Set() const {
    return mFlags.isOn(Flag::IsOverlay);
}

bool OverlayArena::hasNoUnits() const {
    return mUnits.isEmpty();
}

s32 OverlayArena::getNumUnits() const {
    return mUnits.size();
}

bool OverlayArena::isFlag10Set() const {
    return mFlags.isOn(Flag::ReportsOom);
}

bool OverlayArena::isFlag8Set() const {
    return mFlags.isOn(Flag::IsActive);
}

bool OverlayArena::checkIsOom() const {
    if (!mHeap)
        return false;

    const f32 used_size = mUsage1 + mUsage2;
    const size_t heap_size = mHeap->getSize();
    const f32 free_percentage =
        100.0f *
        std::max<f32>(1.0 - used_size / (heap_size - sead::ExpHeap::getManagementAreaSize(8)), 0);

    if (free_percentage < mMinFreePercentage) {
        if (res::returnFalse())
            res::stubbedLogFunction();

        setBloodyMoonReasonForOom_();
        return true;
    }

    return false;
}

// FIXME: figure out what sead function this is
bool seadCheckPointer(void* ptr);

// NON_MATCHING: branching
util::DualHeap* OverlayArena::makeDualHeap(u32 size, const sead::SafeString& name,
                                           sead::Heap::HeapDirection direction,
                                           res::ResourceUnit* unit, bool) {
    if (!mHeap)
        return nullptr;

    const auto alignment = res::getDefaultAlignment();
    const auto lock = sead::makeScopedLock(mCS);

    auto* heap = util::DualHeap::tryCreate(size, name, mHeap, mHeap2, alignment, direction, false);
    if (!heap) {
        if (res::returnFalse())
            res::stubbedLogFunction();

        if (!freeCachedUnits(size))
            return nullptr;

        heap = util::DualHeap::tryCreate(size, name, mHeap, mHeap2, alignment, direction, false);
        if (!heap)
            return nullptr;
    }

    if (unit && !seadCheckPointer(unit)) {
        mUnits.pushBack(unit);
        mFlags.set(Flag::NeedsUnitSort);
    }

    mFlags.set(Flag::Modified);
    return heap;
}

// NON_MATCHING: codegen only; the compiler keeps the two "list exhausted" exits as separate
// blocks (adding a redundant branch) instead of merging them into one result-clearing block. The
// loop, the calls and the returned values are identical.
bool OverlayArena::freeCachedUnits(u32 size) {
    const auto lock = sead::makeScopedLock(mCS);

    res::ResourceUnit* unit = mCachedUnits.popFront();
    while (unit) {
        res::lockCacheCriticalSection();
        if (unit->isNeedToIncrementRefCountSet()) {
            unit->removeFromCache();
            res::unlockCacheCriticalSection();
            res::ResourceMgrTask::instance()->deregisterUnit(unit);
            mCurrentUnit = 0;
            res::ResourceMgrTask::instance()->requestClearCacheForSync(&unit, true, false);
            if (mCurrentUnit >= size)
                return true;
        } else {
            res::unlockCacheCriticalSection();
        }

        unit = mCachedUnits.popFront();
    }

    return false;
}

void OverlayArena::addSize(s32 size) {
    mSize += size;
}

void OverlayArena::addSize2(s32 size) {
    mUsage1 += size;
}

}  // namespace ksys
