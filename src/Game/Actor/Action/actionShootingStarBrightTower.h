#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class ShootingStarBrightTower : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ShootingStarBrightTower, ksys::act::ai::Action)
public:
    explicit ShootingStarBrightTower(const InitArg& arg);
    ~ShootingStarBrightTower() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void createDropActors(const sead::Vector3f& pos);

    // static_param at offset 0x20
    const float* mDisappearDistance_s{};
    // dynamic_param at offset 0x28
    sead::Vector3f* mHitGroundAngle_d{};

    /* 0x30 */ eft::Effect mEffect;
    /* 0x50 */ ksys::act::BaseProcHandle mHandle;
    /* 0x60 */ sead::Vector3f mStarPos = sead::Vector3f::zero;
    /* 0x6c */ sead::Matrix34f mMtx = sead::Matrix34f::ident;
    // The normalised direction in which the ray is cast.
    /* 0x9c */ sead::Vector3f mRayDir = sead::Vector3f::zero;
    /* 0xa8 */ f32 mRayLength = 50.0;
    /* 0xac */ f32 mTimer = 0.0;
};
KSYS_CHECK_SIZE_NX150(ShootingStarBrightTower, 0xb0);

}  // namespace uking::action
