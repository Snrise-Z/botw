#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SiteBossBowChildDeviceRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossBowChildDeviceRoot, ksys::act::ai::Ai)
public:
    explicit SiteBossBowChildDeviceRoot(const InitArg& arg);
    ~SiteBossBowChildDeviceRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void updateDamageAndWaitAS();
    void changeToDestroyChild();
    void changeToNormalWaitChild();
    void changeToNaturalDisappearChild();

    // static_param at offset 0x38
    const float* mXRotateSpeed_s{};
    // static_param at offset 0x40
    const float* mSlowRate_s{};
    // map_unit_param at offset 0x48
    const int* mCount_m{};

    /* 0x50 */ s32 mCount = -1;
    /* 0x54 */ bool mIsReflectAmongChild{};
    /* 0x55 */ bool mIsIgnoreHightOffset{};
    /* 0x56 */ bool _56{};
    /* 0x58 */ sead::Vector3f mTargetPos{};
    /* 0x64 */ s32 mState = 7;
    /* 0x68 */ s32 mPrevState = 7;
    /* 0x70 */ ksys::act::BaseProcLink mParentActor;
    /* 0x80 */ ksys::act::BaseProcLink mTargetLink;
    /* 0x90 */ ksys::Timer mTimer;
    /* 0x9c */ f32 mXRotateAngle{};
};
KSYS_CHECK_SIZE_NX150(SiteBossBowChildDeviceRoot, 0xa0);

}  // namespace uking::ai
