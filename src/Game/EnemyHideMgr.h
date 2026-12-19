#pragma once

#include <cstddef>
#include <cstring>
#include <new>

#include <container/seadListImpl.h>
#include <container/seadObjList.h>
#include <heap/seadDisposer.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadPtrUtil.h>
#include <thread/seadAtomic.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshEdge.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking {

// Undecompiled helper that casts a ray against the ground and object layers.
bool raycastGroundMaybe(const sead::Vector3f& start, const sead::Vector3f& end, s32 type,
                        sead::Vector3f* hit_normal, void* hit_info);

class EnemyHideMgr {
    SEAD_SINGLETON_DISPOSER(EnemyHideMgr)

    EnemyHideMgr();
    virtual ~EnemyHideMgr();

public:
    virtual void clearAllLists();
    virtual void clearAllLists2();
    virtual void nullsub();

    /// A candidate hide point returned by the nav-mesh query.
    struct HidePoint {
        sead::Vector3f mPosition;  // 0x00
        sead::ListNode mListNode;  // 0x10

        /// While the node sits on a free list its first bytes hold the link instead of the
        /// position.
        HidePoint* nextFree() const {
            HidePoint* next;
            memcpy(&next, this, sizeof(void*));
            return next;
        }
        void setNextFree(HidePoint* next) { memcpy(this, &next, sizeof(void*)); }

        void reset() {}
    };
    KSYS_CHECK_SIZE_NX150(HidePoint, 0x20);

    /// A classified hide candidate, together with the position it was classified for.
    struct HideCandidate {
        sead::Vector3f mPosition;        // 0x00
        sead::Vector3f mTargetPosition;  // 0x0c
        sead::ListNode mListNode;        // 0x18

        HideCandidate* nextFree() const {
            HideCandidate* next;
            memcpy(&next, this, sizeof(void*));
            return next;
        }
        void setNextFree(HideCandidate* next) { memcpy(this, &next, sizeof(void*)); }

        void reset() {}
    };
    KSYS_CHECK_SIZE_NX150(HideCandidate, 0x28);

    /// A hide position that has been reserved by a base proc.
    struct ReservedHidePosition {
        ksys::act::BaseProcLink mLink;  // 0x00
        sead::Vector3f mPosition;       // 0x10
        sead::ListNode mListNode;       // 0x20

        ReservedHidePosition* nextFree() const {
            ReservedHidePosition* next;
            memcpy(&next, this, sizeof(void*));
            return next;
        }
        void setNextFree(ReservedHidePosition* next) { memcpy(this, &next, sizeof(void*)); }

        void reset() { mLink.reset(); }
    };
    KSYS_CHECK_SIZE_NX150(ReservedHidePosition, 0x30);

    /// List of hide points backed by a fixed node buffer that is embedded in the list itself.
    class HidePointList : public sead::ListImpl {
    public:
        static constexpr s32 cCapacity = 15;

        HidePointList() { init(); }

        void init() {
            auto* nodes = reinterpret_cast<HidePoint*>(mNodes);
            mFreeList = nodes;
            for (s32 i = 0; i < cCapacity - 1; ++i)
                nodes[i].setNextFree(nodes + i + 1);
            nodes[cCapacity - 1].setNextFree(nullptr);
            mBuffer = nodes;
            mCapacity = cCapacity;
        }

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

        void clear() {
            sead::ListNode* node = mStartEnd.next();
            while (node != &mStartEnd) {
                sead::ListNode* next = node->next();
                erase(node);
                HidePoint* n = getNode(node);
                n->setNextFree(mFreeList);
                mFreeList = n;
                node = next;
            }
        }

        sead::ListNode* begin() { return mStartEnd.next(); }
        sead::ListNode* end() { return &mStartEnd; }

        static HidePoint* getNode(sead::ListNode* node) {
            return reinterpret_cast<HidePoint*>(
                sead::PtrUtil::addOffset(node, -offsetof(HidePoint, mListNode)));
        }

        /// The position is the first member of a hide point and its list node sits at the same
        /// offset as the node of a sead::ObjList<sead::Vector3f> element, so the positions of the
        /// hide points in this list can be iterated with the latter's iterator type.
        sead::ObjList<sead::Vector3f>::iterator positionsBegin() {
            return sead::ObjList<sead::Vector3f>::iterator(&getNode(begin())->mPosition);
        }
        sead::ObjList<sead::Vector3f>::iterator positionsEnd() {
            return sead::ObjList<sead::Vector3f>::iterator(&getNode(end())->mPosition);
        }

    protected:
        HidePoint* mFreeList = nullptr;            // 0x18
        HidePoint* mBuffer = nullptr;              // 0x20
        s32 mCapacity = 0;                         // 0x28
        u8 mNodes[cCapacity * sizeof(HidePoint)];  // 0x2c
    };
    KSYS_CHECK_SIZE_NX150(HidePointList, 0x210);

    /// Fixed-capacity list of hide points backed by a preallocated node buffer that is embedded
    /// in the list itself.
    template <typename Node, s32 N>
    class FixedHideList : public sead::ListImpl {
    public:
        FixedHideList() { init(); }

        void init() {
            Node* nodes = reinterpret_cast<Node*>(mNodes);
            for (s32 i = 0; i < N - 1; ++i)
                nodes[i].setNextFree(nodes + i + 1);
            nodes[N - 1].setNextFree(nullptr);
            mFreeList = nodes;
            mBuffer = nodes;
            mCapacity = N;
        }

        Node* alloc() {
            Node* node = mFreeList;
            if (node)
                mFreeList = node->nextFree();
            return node;
        }

        void pushBack(Node* node) {
            node->mListNode = {};
            sead::ListImpl::pushBack(&node->mListNode);
        }

        /// Unlinks @a node, resets it and puts it back on the free list.
        void eraseAndFree(Node* node) {
            sead::ListImpl::erase(&node->mListNode);
            node->reset();
            node->setNextFree(mFreeList);
            mFreeList = node;
        }

        bool isFull() const { return mCount >= mCapacity; }

        /// Erases every node and puts it back on the free list.
        void clear() {
            sead::ListNode* node = mStartEnd.next();
            while (node != &mStartEnd) {
                sead::ListNode* next = node->next();
                erase(node);
                Node* n = toNode(node);
                n->reset();
                n->setNextFree(mFreeList);
                mFreeList = n;
                node = next;
            }
        }

        sead::ListNode* begin() { return mStartEnd.next(); }
        sead::ListNode* end() { return &mStartEnd; }

        static Node* getNode(sead::ListNode* node) { return toNode(node); }

    private:
        static Node* toNode(sead::ListNode* node) {
            return reinterpret_cast<Node*>(
                sead::PtrUtil::addOffset(node, -offsetof(Node, mListNode)));
        }

        Node* mFreeList;              // 0x18
        Node* mBuffer;                // 0x20
        s32 mCapacity;                // 0x28
        u8 mNodes[N * sizeof(Node)];  // 0x2c
    };

    /// Delegate invoked by the nav-mesh query for every edge that was found.
    class NavMeshEdgeCallback : public sead::IDelegate1R<const ksys::phys::NavMeshEdge&, bool> {
    public:
        bool invoke(const ksys::phys::NavMeshEdge& edge) override;

        FixedHideList<HidePoint, 100>* mList;             // 0x08
        ksys::phys::NavMeshCharacter* mNavMeshCharacter;  // 0x10
        sead::Vector3f mPosition;                         // 0x18
        sead::Vector3f mTargetPosition;                   // 0x24
    };
    KSYS_CHECK_SIZE_NX150(NavMeshEdgeCallback, 0x30);

    /// Delegate that tests whether a position is far away from a nav-mesh segment. Used as part
    /// of a nav-mesh query; undecompiled.
    class NavMeshSegmentQuery : public sead::IDelegate1R<const ksys::phys::NavMeshEdge&, bool> {
    public:
        NavMeshSegmentQuery();
        virtual ~NavMeshSegmentQuery();

        bool invoke(const ksys::phys::NavMeshEdge& edge) override;

    private:
        sead::Vector3f mPosition;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(NavMeshSegmentQuery, 0x18);

    /// Reserves @a position for @a actor. Returns false if @a position overlaps with a position
    /// that is reserved by another actor.
    bool reserveHidePosition(ksys::act::Actor* actor, const sead::Vector3f& position);

    /// Releases the hide position reserved by @a actor, if any.
    void releaseHidePosition(ksys::act::Actor* actor);

    /// Classifies the candidate points collected by queryHideCandidatePoints.
    void classifyHideCandidates(ksys::act::Actor* actor);

    /// Collects hide positions that are not too close to an already reserved position and stores
    /// them in @a out_list. Returns 2 if any position was found, 0 otherwise.
    s32 collectFreeHidePositions(ksys::act::Actor* actor, ksys::phys::NavMeshCharacter* chara,
                                 HidePointList* candidate_list, HidePointList* out_list,
                                 f32 radius);

    /// Runs a nav-mesh edge query around every position in @a candidate_list and stores the
    /// resulting candidate points.
    void queryHideCandidatePoints(ksys::act::Actor* actor, ksys::phys::NavMeshCharacter* chara,
                                  HidePointList* candidate_list, f32 radius);

private:
    /// Clears all of the fixed lists; shared by clearAllLists and clearAllLists2.
    __attribute__((always_inline)) void clearAllListsImpl() {
        mReservedPositions.clear();
        mCandidatePoints.clear();
        mGroundPoints.clear();
        mHideCandidates.clear();
        mFarPoints.clear();
    }

    FixedHideList<ReservedHidePosition, 16> mReservedPositions;  // 0x28
    FixedHideList<HidePoint, 100> mCandidatePoints;              // 0x358
    FixedHideList<HidePoint, 15> mGroundPoints;                  // 0x1008
    FixedHideList<HideCandidate, 15> mHideCandidates;            // 0x1218
    FixedHideList<HidePoint, 15> mFarPoints;                     // 0x14a0

    NavMeshSegmentQuery mSegmentQuery;  // 0x16b0
    sead::Atomic<u32> mListLock;        // 0x16c8

    void lockLists() {
        while (mListLock.load() == 1)
            ;
        while (!mListLock.compareExchange(0, 1))
            ;
    }

    void unlockLists() {
        std::atomic_thread_fence(std::memory_order_seq_cst);
        while (!mListLock.compareExchange(1, 0))
            ;
    }
};
KSYS_CHECK_SIZE_NX150(EnemyHideMgr, 0x16d0);

// Undecompiled helper that runs a nav-mesh edge query for the given bounding box.
void executeNavMeshEdgeQuery(ksys::phys::HavokAI* havokAI,
                             const EnemyHideMgr::NavMeshEdgeCallback& callback,
                             const sead::BoundBox3f& box);

}  // namespace uking
