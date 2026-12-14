#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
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
    /// A pool slot: the cone handed out to callers followed by the list node that chains the
    /// free slots. The cone itself does not own a list node.
    struct ConeEntry {
        Cone cone;            // 0x00
        sead::ListNode node;  // 0x50
    };
    static_assert(sizeof(ConeEntry) == 0x60, "aal::ConeFactory::ConeEntry size mismatch");
    static_assert(offsetof(ConeEntry, node) == 0x50,
                  "aal::ConeFactory::ConeEntry::node offset mismatch");

    static ConeEntry* entryFor(Cone* cone) {
        return static_cast<ConeEntry*>(sead::PtrUtil::addOffset(cone, -offsetof(ConeEntry, cone)));
    }

    // ListImpl's node-based mutators are protected, so expose the few operations we need.
    class ConeList : public sead::ListImpl {
    public:
        void pushBack(Cone* cone) {
            ConeEntry* entry = entryFor(cone);
            entry->node = {};
            ListImpl::pushBack(&entry->node);
        }
        void erase(Cone* cone) { ListImpl::erase(&entryFor(cone)->node); }
        void eraseNode(sead::ListNode* node) { ListImpl::erase(node); }
        s32 indexOf(const Cone* cone) const {
            return ListImpl::indexOf(&entryFor(const_cast<Cone*>(cone))->node);
        }

        sead::ListNode* startNode() const { return mStartEnd.next(); }
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }

        static Cone* toObject(sead::ListNode* node) {
            ConeEntry* entry =
                static_cast<ConeEntry*>(sead::PtrUtil::addOffset(node, -offsetof(ConeEntry, node)));
            return &entry->cone;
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
