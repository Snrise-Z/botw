#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class RemainsWindBatteryRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsWindBatteryRoot, ksys::act::ai::Ai)
public:
    explicit RemainsWindBatteryRoot(const InitArg& arg);
    ~RemainsWindBatteryRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    enum class AimState : u32 {
        Tracking,
        VisualReaction,
        LookingAround,
        Waiting,
    };

    void updateAimTargetPos();
    bool hasLineOfSightToActorInView(ksys::act::BaseProcLink* link, f32* distance,
                                     sead::Vector3f* direction) const;

    AimState mAimState = AimState::Waiting;
    f32 mScanTimer = 0.0f;
    bool mTracking = true;
    bool mHasAimTarget = false;
    gsys::BoneAccessKeyEx mHeadBone;
    gsys::BoneAccessKeyEx mNeckBone;
    f32 mNeckYaw = 0.0f;
    f32 mScanCenterYaw = 0.0f;
    sead::Vector3f mAimTargetPos = sead::Vector3f::zero;
    /// Smoothed local X component used to turn the head relative to the neck.
    f32 mHeadAimX = 0.0f;
};
KSYS_CHECK_SIZE_NX150(RemainsWindBatteryRoot, 0xd0);

}  // namespace uking::ai
