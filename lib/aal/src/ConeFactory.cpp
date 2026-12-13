#include <aal/ConeFactory.h>

#include <new>

#include <aal/Cone.h>
#include <basis/seadNew.h>

namespace aal {

SEAD_SINGLETON_DISPOSER_IMPL(ConeFactory)

// NON_MATCHING: the loop's next-node and end-marker locals differ, which changes the frame layout.
ConeFactory::~ConeFactory() {
    if (!mPool)
        return;

    sead::ListNode* node = mList.startNode();
    sead::ListNode* const end = mList.endNode();
    while (node != end) {
        sead::ListNode* const next = node->next();
        mList.eraseNode(node);

        Cone* cone = ConeList::toObject(node);
        cone->~Cone();
        *reinterpret_cast<Cone**>(cone) = mFreeList;
        mFreeList = cone;

        node = next;
    }

    delete[] mPool;
    mCapacity = 0;
    mFreeList = nullptr;
    mPool = nullptr;
}

void ConeFactory::initialize(s32 num, sead::Heap* heap) {
    if (num - 1 < 0)
        return;

    const s32 block_size = static_cast<s32>(sizeof(Cone));
    u8* pool = sead::AllocBuffer(num * block_size, heap, alignof(Cone));
    if (!pool)
        return;

    mFreeList = reinterpret_cast<Cone*>(pool);
    for (s32 i = 0; i < num - 1; ++i) {
        *reinterpret_cast<Cone**>(pool + i * block_size) =
            reinterpret_cast<Cone*>(pool + (i + 1) * block_size);
    }
    reinterpret_cast<Cone**>(pool)[(num - 1) * (block_size / static_cast<s32>(sizeof(void*)))] =
        nullptr;

    mPool = pool;
    mCapacity = num;
}

// NON_MATCHING: the list node's links are cleared in a different order and the lock release is
// scheduled differently.
Cone* ConeFactory::create() {
    if (!mPool)
        return nullptr;

    mCriticalSection.lock();
    if (mList.size() >= mCapacity) {
        mCriticalSection.unlock();
        return nullptr;
    }

    Cone* cone = mFreeList;
    if (cone)
        mFreeList = *reinterpret_cast<Cone**>(cone);

    new (cone) Cone;
    cone->mListNode = {};
    mList.pushBack(cone);

    mCriticalSection.unlock();
    return cone;
}

// NON_MATCHING: the list base address is materialized before the lock instead of after, which
// changes the frame layout.
void ConeFactory::destroy(Cone* cone) {
    if (!mPool)
        return;

    mCriticalSection.lock();
    if (mList.indexOf(cone) >= 0) {
        mList.erase(cone);
        cone->~Cone();
        *reinterpret_cast<Cone**>(cone) = mFreeList;
        mFreeList = cone;
    }
    mCriticalSection.unlock();
}

}  // namespace aal
