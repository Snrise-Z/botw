#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace xlink2 {
class HandleSLink;
}

namespace ksys::phys {
class StaticCompoundRigidBodyGroup;
}

namespace uking::action {

class DungeonRotateGyro : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DungeonRotateGyro, ksys::act::ai::Action)
public:
    explicit DungeonRotateGyro(const InitArg& arg);
    ~DungeonRotateGyro() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mSlerpRatio_s{};
    // static_param at offset 0x28
    const bool* mIsUseInstParamSlerpRatio_s{};
    // map_unit_param at offset 0x30
    const int* mInitDgnPriority_m{};
    // map_unit_param at offset 0x38
    const float* mGyroSlerpRatio_m{};

    s32 mTransformIndex = -1;
    ksys::phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup = nullptr;
    sead::Vector3f mAxisX;
    sead::Vector3f mAxisY;
    sead::Vector3f mAxisZ;
    sead::Matrix33f mRotation = sead::Matrix33f::ident;
    sead::Matrix33f mInitialMotionMtx = sead::Matrix33f::ident;
    sead::Matrix33f mPlayerYawMtx = sead::Matrix33f::ident;
    sead::Matrix33f mPrevRotation = sead::Matrix33f::ident;
    xlink2::HandleSLink* mRotateHandle = nullptr;
    f32 mRotateSpeedSamples[6];
    s32 mSampleIndex = 0;
};
KSYS_CHECK_SIZE_NX150(DungeonRotateGyro, 0x130);

}  // namespace uking::action
