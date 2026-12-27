#pragma once

#include <container/seadPtrArray.h>
#include <new>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class CharacterController;
class NavMeshCharacter;
}  // namespace ksys::phys

namespace uking::action {

class RandomMoveAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RandomMoveAction, ksys::act::ai::Action)
public:
    explicit RandomMoveAction(const InitArg& arg);
    ~RandomMoveAction() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// A candidate destination position found while looking for a random target.
    struct TargetPosCandidate {
        union {
            /// Next free slot, only valid while the candidate is unused.
            TargetPosCandidate* mNext;
            sead::Vector3f mPos;
        };
    };
    KSYS_CHECK_SIZE_NX150(TargetPosCandidate, 0x10);

    /// A preallocated pool of candidate destination positions paired with the list of the
    /// positions that were picked.
    struct TargetPosCandidateList {
        static constexpr s32 cMaxNumCandidates = 16;

        /// calc_ links one free node for each slot before calling collectTargetPosCandidates.
        void add(const sead::Vector3f& pos) {
            if (mCandidates.isFull())
                return;
            auto* node = mFreeList;
            if (node)
                mFreeList = node->mNext;
            // The link and position share storage. Activate the position only after popping the
            // node.
            new (&node->mPos) sead::Vector3f(pos);
            mCandidates.pushBack(node);
        }

        sead::PtrArray<TargetPosCandidate> mCandidates;  // 0x00
        TargetPosCandidate* mFreeList = nullptr;         // 0x10
        TargetPosCandidate* mNodes = nullptr;            // 0x18
        TargetPosCandidate mStorage[cMaxNumCandidates];  // 0x20
        TargetPosCandidate* mBuffer[cMaxNumCandidates];  // 0x120
    };
    KSYS_CHECK_SIZE_NX150(TargetPosCandidateList, 0x1a0);

    virtual s32 collectTargetPosCandidates(TargetPosCandidateList* list,
                                           ksys::phys::NavMeshCharacter* nav_mesh);

    /// Asks the character's nav mesh character to move again.
    virtual void resumeNavMeshMove(ksys::phys::CharacterController* cc,
                                   ksys::phys::NavMeshCharacter* nav_mesh);

    // static_param at offset 0x20
    const bool* mIsSuccessWhenGoalReached_s{};
    // 0x28
    sead::Vector3f mTargetPos;
    // 0x34
    f32 mTimer{};
};

}  // namespace uking::action
