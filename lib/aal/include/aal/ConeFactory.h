#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadPtrUtil.h>
#include <thread/seadCriticalSection.h>

#include <aal/Cone.h>

namespace aal {

/// Pools and hands out the cones used by the audio attenuation system.
class ConeFactory : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ConeFactory)

    ConeFactory() = default;

public:
    virtual ~ConeFactory();

    /// Allocates a pool of @a num cones in @a heap.
    void initialize(s32 num, sead::Heap* heap);

    /// Returns a cone from the pool, or null if the pool is exhausted.
    Cone* create();

    /// Returns a cone to the pool.
    void destroy(Cone* cone);

private:
    // ListImpl's node-based mutators are protected, so expose the few operations we need.
    class ConeList : public sead::ListImpl {
    public:
        void pushBack(Cone* cone) { ListImpl::pushBack(&cone->mListNode); }
        void erase(Cone* cone) { ListImpl::erase(&cone->mListNode); }
        void eraseNode(sead::ListNode* node) { ListImpl::erase(node); }
        s32 indexOf(const Cone* cone) const { return ListImpl::indexOf(&cone->mListNode); }

        sead::ListNode* startNode() const { return mStartEnd.next(); }
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }

        static Cone* toObject(sead::ListNode* node) {
            return static_cast<Cone*>(sead::PtrUtil::addOffset(node, -offsetof(Cone, mListNode)));
        }
    };

    /* 0x28 */ ConeList mList;
    /* 0x40 */ Cone* mFreeList = nullptr;
    /* 0x48 */ u8* mPool = nullptr;
    /* 0x50 */ s32 mCapacity = 0;
    /* 0x58 */ sead::CriticalSection mCriticalSection;
};
static_assert(sizeof(ConeFactory) == 0x98, "aal::ConeFactory size mismatch");

}  // namespace aal
