#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace xlink2 {
class HandleSLink;
}

namespace ksys::phys {
class StaticCompoundRigidBodyGroup;
}

namespace uking::action {

class DungeonRotateSymmetry : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DungeonRotateSymmetry, ksys::act::ai::Action)
public:
    explicit DungeonRotateSymmetry(const InitArg& arg);
    ~DungeonRotateSymmetry() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void applyParams() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x20
    const int* mInitDgnPriority_m{};
    // map_unit_param at offset 0x28
    const int* mCameraPattern_m{};
    // map_unit_param at offset 0x30
    const int* mRemainsPartType_m{};
    // map_unit_param at offset 0x38
    const float* mTiltAngle_m{};
    // map_unit_param at offset 0x40
    const float* mTiltAngularSpeed_m{};
    // map_unit_param at offset 0x48
    const float* mInitDgnRotRad_m{};
    // map_unit_param at offset 0x50
    const float* mCameraPower_m{};
    // map_unit_param at offset 0x58
    const float* mCameraRange_m{};

    sead::Vector3f mRotationAxis = sead::Vector3f::zero;
    f32 mTargetRotRad = 0.0f;
    f32 mCurrentRotRad = 0.0f;
    f32 mRotateSpeed = 0.0f;
    ksys::phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup = nullptr;
    s32 mFieldBodyGroupIdx = -1;
    s8 mRotationPhase = 0;
    bool mPrevBasicSignal = false;
    bool mReachedTarget = false;
    xlink2::HandleSLink* mRotateHandle = nullptr;
    s32 mRotateSoundFadeDelay = 0;
};
KSYS_CHECK_SIZE_NX150(DungeonRotateSymmetry, 0x98);

}  // namespace uking::action
