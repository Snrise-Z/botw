#pragma once

#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionSiteBossThrowParts.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SiteBossSwordThrowElectricBall : public SiteBossThrowParts {
    SEAD_RTTI_OVERRIDE(SiteBossSwordThrowElectricBall, SiteBossThrowParts)
public:
    explicit SiteBossSwordThrowElectricBall(const InitArg& arg);
    ~SiteBossSwordThrowElectricBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    const sead::SafeString& getPartsName() override;
    void throwParts() override;

    // static_param at offset 0xc8
    const float* mMoveSpeed_s{};
    // static_param at offset 0xd0
    const sead::Vector3f* mMoveOffset_s{};
    sead::Vector3f mMoveTarget;
    f32 mMoveSpeed{};
    sead::Matrix33f mRotation;
    sead::SafeArray<sead::FixedSafeString<32>, 3> mElectricBallNames;
};
KSYS_CHECK_SIZE_NX150(SiteBossSwordThrowElectricBall, 0x1b8);

}  // namespace uking::action
