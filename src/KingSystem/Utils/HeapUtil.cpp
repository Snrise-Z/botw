#include "KingSystem/Utils/HeapUtil.h"
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <new>
#include <prim/seadScopedLock.h>
#include <prim/seadStringBuilder.h>
#include <stream/seadStream.h>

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

}  // namespace ksys::util
