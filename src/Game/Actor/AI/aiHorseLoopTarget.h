#pragma once

#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace ksys::map {
class Rail;
}

namespace uking::ai {

class HorseLoopTarget;

/// Sets the target's rail point index to the point closest to the actor it belongs to.
void initRailPointIndexNearestToActor(HorseLoopTarget* self);
/// Moves the target's rail point index one point forwards or backwards.
void advanceRailPointIndex(HorseLoopTarget* self);

class HorseLoopTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseLoopTarget, ksys::act::ai::Ai)
public:
    explicit HorseLoopTarget(const InitArg& arg);
    ~HorseLoopTarget() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    /// Returns the rail that the horse follows, or null if it does not have one.
    virtual ksys::map::Rail* getRail();
    /// Returns the position of the rail point the horse is currently heading to.
    sead::Vector3f getCurrentRailPointPos();

protected:
    void calc_() override;

    /// A target position the horse can move to. While the candidate is unused, its first word
    /// links it into the pool's free list.
    struct TargetPosCandidate {
        TargetPosCandidate() {}
        union {
            TargetPosCandidate* mNext;
            sead::Vector3f mPos;
        };
    };
    KSYS_CHECK_SIZE_NX150(TargetPosCandidate, 0x10);

    /// A preallocated pool of target positions and the array of the ones currently in use.
    struct TargetPosCandidateList {
        static constexpr s32 cMaxNumCandidates = 10;

        TargetPosCandidateList() {
            mFreeList = mStorage;
            mNodes = mStorage;
            for (s32 i = 0; i < cMaxNumCandidates - 1; ++i)
                mStorage[i].mNext = &mStorage[i + 1];
            mStorage[cMaxNumCandidates - 1].mNext = nullptr;
            mCandidates.setBuffer(cMaxNumCandidates, mBuffer);
        }

        sead::PtrArray<TargetPosCandidate> mCandidates;  // 0x50
        TargetPosCandidate* mFreeList = nullptr;         // 0x60
        TargetPosCandidate* mNodes = nullptr;            // 0x68
        TargetPosCandidate mStorage[cMaxNumCandidates];  // 0x70
        TargetPosCandidate* mBuffer[cMaxNumCandidates];  // 0x110
    };
    KSYS_CHECK_SIZE_NX150(TargetPosCandidateList, 0x110);

    friend void initRailPointIndexNearestToActor(HorseLoopTarget* self);
    friend void advanceRailPointIndex(HorseLoopTarget* self);

    // static_param at offset 0x38
    sead::SafeString mTargetName_s{};
    // static_param at offset 0x48
    const bool* mIsFlip_s{};

    TargetPosCandidateList mTargetPosList;  // 0x50
    /// Index of the rail point the horse is currently heading to.
    s32 mRailPointIndex{};  // 0x160
    /// Direction along the rail; 1 for forwards, -1 for backwards.
    s32 mRailPointDirection = 1;  // 0x164
    ksys::map::Rail* mRail{};     // 0x168
};
KSYS_CHECK_SIZE_NX150(HorseLoopTarget, 0x170);

}  // namespace uking::ai
