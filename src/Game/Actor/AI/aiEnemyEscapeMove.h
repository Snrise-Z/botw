#pragma once

#include <cstring>

#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Physics/NavMesh/physNavMeshEdge.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyEscapeMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyEscapeMove, ksys::act::ai::Ai)
public:
    explicit EnemyEscapeMove(const InitArg& arg);
    ~EnemyEscapeMove() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// A candidate escape position collected from the nav-mesh edges around the actor.
    struct EscapeCandidate {
        sead::Vector3f mPosition;  // 0x00
        /// How well the escape direction and the direction to the position agree.
        f32 mEscapeDirDot;         // 0x0c
        sead::ListNode mListNode;  // 0x10

        /// While the candidate sits on a free list its first bytes hold the next free node.
        EscapeCandidate* nextFree() const {
            EscapeCandidate* next;
            memcpy(&next, this, sizeof(void*));
            return next;
        }
        void setNextFree(EscapeCandidate* next) { memcpy(this, &next, sizeof(void*)); }
    };
    KSYS_CHECK_SIZE_NX150(EscapeCandidate, 0x20);

    /// Fixed-capacity list of escape candidates backed by a node buffer embedded in the list.
    class EscapeCandidateList : public sead::ListImpl {
    public:
        static constexpr s32 cCapacity = 100;

        EscapeCandidateList() { init(); }

        void init() {
            auto* nodes = reinterpret_cast<EscapeCandidate*>(mNodes);
            for (s32 i = 0; i < cCapacity - 1; ++i)
                nodes[i].setNextFree(nodes + i + 1);
            nodes[cCapacity - 1].setNextFree(nullptr);
            mFreeList = nodes;
            mBuffer = nodes;
            mCapacity = cCapacity;
        }

        EscapeCandidate* alloc() {
            EscapeCandidate* node = mFreeList;
            if (node)
                mFreeList = node->nextFree();
            return node;
        }

        void pushBack(EscapeCandidate* node) {
            node->mListNode = {};
            sead::ListImpl::pushBack(&node->mListNode);
        }

        bool isFull() const { return mCount >= mCapacity; }

    protected:
        EscapeCandidate* mFreeList = nullptr;            // 0x18
        EscapeCandidate* mBuffer = nullptr;              // 0x20
        s32 mCapacity = 0;                               // 0x28
        u8 mNodes[cCapacity * sizeof(EscapeCandidate)];  // 0x2c
    };
    KSYS_CHECK_SIZE_NX150(EscapeCandidateList, 0xcb0);

    /// Delegate invoked by the nav-mesh edge query for every edge around the actor.
    class NavMeshEdgeCallback : public sead::IDelegate1R<const ksys::phys::NavMeshEdge&, bool> {
    public:
        bool invoke(const ksys::phys::NavMeshEdge& edge) override;

        EscapeCandidateList* mList;  // 0x08
        /// Position of the actor the escape candidates are collected for.
        sead::Vector3f mPosition;  // 0x10
        /// Position of the target the actor is escaping from.
        sead::Vector3f mTargetPosition;  // 0x1c
        /// Horizontal direction pointing away from the target; not normalized.
        sead::Vector3f mEscapeDir;  // 0x28
        /// Minimum distance a candidate must keep from the actor and from the target.
        f32 mMinDistance;  // 0x34
    };
    KSYS_CHECK_SIZE_NX150(NavMeshEdgeCallback, 0x38);

private:
    bool isEscapePosReachable(sead::Vector3f* out) const;

protected:
    void calc_() override;

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // static_param at offset 0x40
    const float* mBehindCheckDist_s{};
    // 0x48: position the straight escape child is sent to
    sead::Vector3f mEscapePos{};
    // 0x58
    EscapeCandidateList mEscapeCandidates;
    // Never referenced by decompiled code yet.
    u8 _d08[0x28];  // 0xd08
};
KSYS_CHECK_SIZE_NX150(EnemyEscapeMove, 0xd30);

}  // namespace uking::ai
