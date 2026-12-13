#include "KingSystem/Utils/HeapUtil.h"
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <new>
#include <prim/seadScopedLock.h>
#include <prim/seadStringBuilder.h>
#include <stream/seadStream.h>
#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/ksys.h"

namespace ksys::util {

DualHeap* DualHeap::create(size_t size, const sead::SafeString& name, Heap* parent1, Heap* parent2,
                           s32 alignment, HeapDirection direction, bool b) {
    return tryCreate(size, name, parent1, parent2, alignment, direction, b);
}

void* DualHeap::tryAlloc(size_t size, s32 alignment, bool* ok) {
    void* ptr = sead::ExpHeap::tryAlloc(size, alignment);
    if (!ptr && mHeap2) {
        mHeap2AllocatedSize += size;
        ptr = mHeap2->tryAlloc(size, alignment);
        *ok = ptr != nullptr;
    } else {
        *ok = false;
    }
    return ptr;
}

size_t DualHeap::getFreeSize() const {
    return sead::ExpHeap::getFreeSize();
}

size_t DualHeap::getMaxAllocatableSize(int alignment) const {
    return sead::ExpHeap::getMaxAllocatableSize(alignment);
}

void DualHeap::dumpYAML(sead::WriteStream& stream, int level) const {
    const sead::ConditionalScopedLock<sead::CriticalSection> lock(
        const_cast<sead::CriticalSection*>(&mCS), isLockEnabled());

    sead::FixedStringBuilder<128> sb;

    // The original calls these through the base class, so keep the virtual dispatch.
    const sead::Heap* heap = this;

    sb.append(' ', level);
    sb.appendWithFormat("- name: \"%s\"\n", getName().cstr());
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  start_address: 0x%p\n", heap->getStartAddress());
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  end_address: 0x%p\n", heap->getEndAddress());
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  parent: %s\n", mParent ? mParent->getName().cstr() : "--");
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  direction: %s\n",
                        mDirection == cHeapDirection_Forward ? "Forward" : "Reverse");
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  size: %d\n", heap->getSize());
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  free_size: %d\n", sead::ExpHeap::getFreeSize());
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  max_allocatable_size: %d\n",
                        sead::ExpHeap::getMaxAllocatableSize(sizeof(void*)));
    stream.writeDecorationText(sb);

    sb.append(' ', level);
    sb.appendWithFormat("  heap_type: DualHeap\n");
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  alloc_mode: %s\n",
                        getAllocMode() == AllocMode::FirstFit ? "First Fit" : "Best Fit");
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  use_list_size: %d\n", mUseList.size());
    stream.writeDecorationText(sb);

    sb.clear();
    sb.append(' ', level);
    sb.appendWithFormat("  free_list_size: %d\n", mFreeList.size());
    stream.writeDecorationText(sb);
}

// NON_MATCHING: codegen only: the zero-size case is laid out in the opposite order, the two
// allocation results share one stack slot instead of using two separate ones, and two pointer
// additions have their operands exchanged. The same operations are performed in the same order.
sead::Heap* tryCreateDualHeap(size_t size, const sead::SafeString& name, sead::Heap* heap1,
                              sead::Heap* heap2, sead::Heap::HeapDirection direction, bool b) {
    constexpr s32 alignment = sizeof(void*);

    if (size == 0)
        size = heap1->getMaxAllocatableSize(alignment);

    size = (size + 7) & ~size_t(7);
    if (size < sizeof(DualFrameHeap))
        return nullptr;

    void* mem;
    if (auto* dual = sead::DynamicCast<DualHeap>(heap1)) {
        bool ok = false;
        mem = dual->tryAlloc(size, direction * alignment, &ok);
        if (ok)
            heap1 = dual->getHeap2();
    } else if (auto* dual_frame = sead::DynamicCast<DualFrameHeap>(heap1)) {
        bool ok = false;
        mem = dual_frame->tryAllocFromFrameHeapOrEmergency(size, direction * alignment, &ok);
        if (ok)
            heap1 = dual_frame->getHeap2();
    } else {
        mem = heap1->tryAlloc(size, direction * alignment);
    }

    if (!mem)
        return nullptr;

    auto dir = direction;
    if (heap1->mDirection == sead::Heap::cHeapDirection_Reverse)
        dir = static_cast<sead::Heap::HeapDirection>(-static_cast<int>(direction));

    DualFrameHeap* heap;
    if (dir == sead::Heap::cHeapDirection_Forward) {
        heap = new (mem) DualFrameHeap(name, heap1, mem, size, dir, b, heap2);
    } else {
        void* address = static_cast<u8*>(mem) + size - sizeof(DualFrameHeap);
        heap = new (address) DualFrameHeap(name, heap1, mem, size, dir, b, heap2);
    }

    heap->initialize_();
    heap1->pushBackChild_(heap);
    return heap;
}

sead::Heap* createDualHeap(size_t size, const sead::SafeString& name, sead::Heap* heap1,
                           sead::Heap* heap2, sead::Heap::HeapDirection direction, bool b) {
    return tryCreateDualHeap(size, name, heap1, heap2, direction, b);
}

void* DualFrameHeap::tryAllocFromFrameHeapOrEmergency(size_t size, s32 alignment, bool* ok) {
    void* ptr = sead::FrameHeap::tryAlloc(size, alignment);
    if (!ptr && mHeap2) {
        if (mHeap2AllocatedSize == 0 && mHeap2->getName() == "EmergencyHeap") {
            if (ksys::PlayReportMgr::instance() && ksys::PlayReportMgr::instance()->getReporter())
                ksys::reportEmergencyHeapUse(this);
        }

        mHeap2AllocatedSize += size;
        ptr = mHeap2->tryAlloc(size, alignment);
        *ok = ptr != nullptr;
    } else {
        *ok = false;
    }
    return ptr;
}

// NON_MATCHING: codegen only: this sead version does not declare FrameHeap::adjustBack_, so the
// short body of that helper is inlined instead of being called. The reverse direction already
// uses the same inline form as the original.
size_t DualFrameHeap::adjust() {
    sead::Heap* parent = mParent;
    if (!parent)
        return mSize;

    const sead::ConditionalScopedLock<sead::CriticalSection> lock(&mCS, isLockEnabled());
    const sead::ConditionalScopedLock<sead::CriticalSection> parent_lock(&parent->mCS,
                                                                         parent->isLockEnabled());

    if (mDirection == sead::Heap::cHeapDirection_Forward) {
        if (mState.mTailPtr != static_cast<u8*>(mStart) + mSize)
            return mSize;

        size_t size = reinterpret_cast<uintptr_t>(mState.mHeadPtr) - getStartAddress();
        if (parent->resizeBack(mStart, size)) {
            mState.mTailPtr = mState.mHeadPtr;
            mSize = size;
        } else {
            size = mSize;
        }
        return size;
    }

    if (mState.mHeadPtr == mStart) {
        const size_t size = getEndAddress() - reinterpret_cast<uintptr_t>(mState.mTailPtr);
        if (parent->resizeFront(mStart, size)) {
            mSize = size;
            mState.mHeadPtr = mState.mTailPtr;
            mStart = mState.mTailPtr;
        }
    }
    return mSize;
}

// NON_MATCHING: codegen only: the scoped lock is expanded with an explicit lock/unlock pair and
// the instructions are scheduled differently; the same operations are performed in the same order.
void* DualFrameHeap::tryAlloc(size_t size, s32 alignment) {
    if (isLockEnabled())
        mCS.lock();

    void* ptr = sead::FrameHeap::tryAlloc(size, alignment);
    if (!ptr && mHeap2) {
        if (mHeap2AllocatedSize == 0 && mHeap2->getName() == "EmergencyHeap") {
            if (ksys::PlayReportMgr::instance() && ksys::PlayReportMgr::instance()->getReporter())
                ksys::reportEmergencyHeapUse(this);
        }

        mHeap2AllocatedSize += size;
        ptr = mHeap2->tryAlloc(size, alignment);
    }

    if (isLockEnabled())
        mCS.unlock();
    return ptr;
}

void DualFrameHeap::free(void* ptr) {
    if (sead::FrameHeap::isInclude(ptr)) {
        sead::FrameHeap::free(ptr);
        return;
    }

    if (mHeap2 && mHeap2->isInclude(ptr))
        mHeap2->free(ptr);
}

// NON_MATCHING: codegen only: the Heap::dispose_ cleanup call before the state reset is absent
// because this sead version does not declare it (see LIBRARY GAP below); the reset itself only
// differs in the operand order of one pointer addition.
void DualFrameHeap::freeAll() {
    const sead::ConditionalScopedLock<sead::CriticalSection> lock(&mCS, isLockEnabled());

    // Reset the free areas to their initial state.
    const bool forward = mDirection == sead::Heap::cHeapDirection_Forward;
    mState.mHeadPtr =
        forward ? static_cast<u8*>(mStart) + sizeof(DualFrameHeap) : static_cast<u8*>(mStart);
    mState.mTailPtr = static_cast<u8*>(mStart) + (forward ? mSize : mSize - sizeof(DualFrameHeap));
}

// NON_MATCHING: codegen only: the addition of the two free sizes is scheduled after the virtual
// call to getSize() instead of before it. The operations and their order are the same.
size_t DualFrameHeap::getFreeSize() const {
    size_t free_size = sead::FrameHeap::getFreeSize();
    if (mHeap2)
        free_size += mHeap2->getFreeSize();

    return sead::MathSizeT::min(free_size, getSize());
}

// NON_MATCHING: codegen only: the maximum is chosen after the virtual call to getSize() instead
// of before it. The operations and their order are the same.
size_t DualFrameHeap::getMaxAllocatableSize(int alignment) const {
    size_t size = sead::FrameHeap::getMaxAllocatableSize(alignment);
    if (mHeap2)
        size = sead::MathSizeT::max(size, mHeap2->getMaxAllocatableSize(alignment));

    return sead::MathSizeT::min(size, getSize());
}

bool DualFrameHeap::isInclude(const void* ptr) const {
    const bool forward = mDirection == sead::Heap::cHeapDirection_Forward;
    const auto start = forward ? reinterpret_cast<uintptr_t>(mStart) + sizeof(DualFrameHeap) :
                                 reinterpret_cast<uintptr_t>(mStart);
    const auto end =
        (forward ? mSize : mSize - sizeof(DualFrameHeap)) + reinterpret_cast<uintptr_t>(mStart);
    const auto address = reinterpret_cast<uintptr_t>(ptr);

    return (end > address) & (start <= address);
}

// NON_MATCHING: codegen only: the registers used for the two pointers and the direction flag are
// swapped, so the same comparisons use different registers.
bool DualFrameHeap::isEmpty() const {
    const bool forward = mDirection == sead::Heap::cHeapDirection_Forward;

    if (mState.mHeadPtr !=
        (forward ? static_cast<u8*>(mStart) + sizeof(DualFrameHeap) : static_cast<u8*>(mStart)))
        return false;

    return mState.mTailPtr ==
           static_cast<u8*>(mStart) + (forward ? mSize : mSize - sizeof(DualFrameHeap));
}

bool DualFrameHeap::isAdjustable() const {
    return false;
}

void DualFrameHeap::genInformation_(sead::hostio::Context* context) {
    if (isLockEnabled())
        sead::Heap::genInformation_(context);
}

void DualFrameHeap::makeMetaString_(sead::BufferedSafeString* string) {
    if (isLockEnabled()) {
        sead::Heap::makeMetaString_(string);
        return;
    }

    string->copy("Icon=CIRCLE_BLACK");
}

// LIBRARY GAP: sead::Heap::dispose_ (0x7100b08490) is not declared in this sead version. The
// original destructor calls it, which also forces the vtable stores; without it the destructor
// collapses to a tail call of the base destructor. Postponed until the declaration exists.
// DualFrameHeap::~DualFrameHeap() {}

}  // namespace ksys::util
