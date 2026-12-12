#pragma once

#include <cstring>

#include <container/seadListImpl.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>

#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshEdge.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class EnemyHideMgr {
    SEAD_SINGLETON_DISPOSER(EnemyHideMgr)

    EnemyHideMgr();
    virtual ~EnemyHideMgr();

public:
    /// Node in a hide point list. Its first bytes hold the free-list link instead of the position
    /// while the node is not in use.
    struct HidePoint {
        sead::Vector3f mPosition;  // 0x00
        sead::ListNode mListNode;  // 0x10

        HidePoint* nextFree() const {
            HidePoint* next;
            memcpy(&next, &mPosition, sizeof(next));
            return next;
        }
    };
    KSYS_CHECK_SIZE_NX150(HidePoint, 0x20);

    /// Fixed-capacity list of hide points backed by a preallocated node buffer.
    class HidePointList : public sead::ListImpl {
    public:
        HidePoint* alloc() {
            HidePoint* node = mFreeList;
            if (node)
                mFreeList = node->nextFree();
            return node;
        }

        void pushBack(HidePoint* node) {
            node->mListNode = {};
            sead::ListImpl::pushBack(&node->mListNode);
        }

        bool isFull() const { return mCount >= mCapacity; }

    private:
        HidePoint* mFreeList = nullptr;  // 0x18
        HidePoint* mBuffer = nullptr;    // 0x20
        s32 mCapacity = 0;               // 0x28
    };
    KSYS_CHECK_SIZE_NX150(HidePointList, 0x30);

    /// Delegate invoked by the nav-mesh query for every edge that was found.
    class NavMeshEdgeCallback : public sead::IDelegate1R<const ksys::phys::NavMeshEdge&, bool> {
    public:
        bool invoke(const ksys::phys::NavMeshEdge& edge) override;

    private:
        HidePointList* mList;                             // 0x08
        ksys::phys::NavMeshCharacter* mNavMeshCharacter;  // 0x10
        sead::Vector3f mPosition;                         // 0x18
        sead::Vector3f mTargetPosition;                   // 0x24
    };
    KSYS_CHECK_SIZE_NX150(NavMeshEdgeCallback, 0x30);

private:
    // TODO: the rest of the class layout has not been decompiled yet.
    u8 _28[0x16d0 - 0x28];
};
KSYS_CHECK_SIZE_NX150(EnemyHideMgr, 0x16d0);

}  // namespace uking
