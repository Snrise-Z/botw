#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class BaseProc;
}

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
    bool handleMessage_(const ksys::Message& message) override;

    void updateDamageAndWaitAS();
    void changeToDestroyChild();
    void changeToNormalWaitChild();
    void changeToNaturalDisappearChild();

    /// Payload of the messages that drive the child device's state machine.
    struct Payload {
        /* 0x00 */ ksys::act::BaseProc* mParentProc;
        /* 0x08 */ ksys::act::BaseProcLink* mTargetLink;
        /* 0x10 */ sead::Vector3f mTargetPos;
        /* 0x1c */ s32 mCount;
        /// Bit 0: reflect among the children; bit 1: ignore the height offset.
        /* 0x20 */ u32 mFlags;
    };
    KSYS_CHECK_SIZE_NX150(Payload, 0x28);

    // static_param at offset 0x38
    const float* mXRotateSpeed_s{};
    // static_param at offset 0x40
    const float* mSlowRate_s{};
    // map_unit_param at offset 0x48
    const int* mCount_m{};

    /// The ID of this child device; passed to the children and reported to the root AI.
    /* 0x50 */ s32 mCount = -1;
    /* 0x54 */ bool mIsReflectAmongChild{};
    /* 0x55 */ bool mIsIgnoreHeightOffset{};
    /// Whether the weak point was disabled by a message and therefore has to be re-enabled.
    /* 0x56 */ bool mIsWeakPointDisabled{};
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
