#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class NavSearchControl;
}

namespace ksys::phys {
class NavMeshCharacter;
}

namespace uking::ai {

class GiantNavMoveTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GiantNavMoveTarget, ksys::act::ai::Ai)
public:
    explicit GiantNavMoveTarget(const InitArg& arg);
    ~GiantNavMoveTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void startMove();

    void updateGoalPos();
    void changeToGoStraight();
    void changeToLookAroundChild();
    bool tryChangeToMove();
    f32 getReachDist() const;

    /// Delegate handed to the nav-mesh face search run by GiantNavMoveTarget::startMove.
    /// Accepts a face when it passes the character's nav-mesh face filter and, when asked to,
    /// writes the face's centroid to @a mOutPos.
    class FaceCentroidCallback : public sead::IDelegate1R<void*, bool> {
    public:
        bool invoke(void* face) override;

        sead::Vector3f* mOutPos = nullptr;           // 0x08
        ksys::phys::NavMeshCharacter* mCharacter{};  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(FaceCentroidCallback, 0x18);

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mReachTargetArea_s{};
    // static_param at offset 0x48
    const float* mRepathTime_s{};
    // static_param at offset 0x50
    const float* mTooFarDist_s{};
    // static_param at offset 0x58
    const float* mTargetVMax_s{};
    // static_param at offset 0x60
    const float* mTargetVMin_s{};
    // static_param at offset 0x68
    const float* mFrontAngle_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    act::NavSearchControl* mSearchControl{};
    ksys::Timer mRepathTimer;
};
KSYS_CHECK_SIZE_NX150(GiantNavMoveTarget, 0x90);

}  // namespace uking::ai
