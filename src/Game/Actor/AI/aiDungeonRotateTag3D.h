#pragma once

#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace xlink2 {
class HandleSLink;
}

namespace ksys::phys {
class StaticCompoundRigidBodyGroup;
}

namespace uking::ai {

class DungeonRotateTag3D : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DungeonRotateTag3D, ksys::act::ai::Ai)
public:
    explicit DungeonRotateTag3D(const InitArg& arg);
    ~DungeonRotateTag3D() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual bool checkAxisSignalChanged(s32* axis);
    virtual void updateAxisSignals();
    virtual void onReturnToWait();

    // static_param at offset 0x38
    const float* mTargetRad_s{};
    // map_unit_param at offset 0x40
    const int* mCameraPattern_m{};
    // map_unit_param at offset 0x48
    const int* mRemainsPartType_m{};
    // map_unit_param at offset 0x50
    const float* mTiltAngularSpeed_m{};
    // map_unit_param at offset 0x58
    const float* mCameraPower_m{};
    // map_unit_param at offset 0x60
    const float* mCameraRange_m{};

    sead::SafeArray<bool, 6> mAxisSignals;
    ksys::phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup = nullptr;
    sead::Matrix34f mRotation = sead::Matrix34f::ident;
    sead::Matrix34f mAccumulatedRotation = sead::Matrix34f::ident;
    sead::Vector3f mRotationAxis = sead::Vector3f::zero;
    s32 mFieldBodyGroupIdx = -1;
    s32 mTransformIndex = 0;
    f32 mCurrentRotRad = 0.0f;
    f32 mRotateSpeed = 0.0f;
    bool mSendRotationState = false;
    bool mReachedTarget = false;
    f32 mTargetRotRad = 0.0f;
    xlink2::HandleSLink* mRotateHandle = nullptr;
    s32 mRotateSoundFadeDelay = 0;
};
KSYS_CHECK_SIZE_NX150(DungeonRotateTag3D, 0x110);

}  // namespace uking::ai
