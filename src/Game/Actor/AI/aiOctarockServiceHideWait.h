#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class OctarockServiceHideWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(OctarockServiceHideWait, ksys::act::ai::Ai)
public:
    explicit OctarockServiceHideWait(const InitArg& arg);
    ~OctarockServiceHideWait() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Turns off the "AutoAim" attention client, turns on "AutoAimHidden" and changes to the
    /// waiting child for a random amount of time.
    void changeToStandby();

    /// Writes the position of a perceived target to @a out and returns whether one was found.
    bool getTargetAwarenessPos(sead::Vector3f* out);

    // static_param at offset 0x38
    const float* mSafeAreaDist_s{};
    // static_param at offset 0x40
    const float* mSafeAreaDistRange_s{};
    // static_param at offset 0x48
    const float* mMinWaitTime_s{};
    // static_param at offset 0x50
    const float* mMinWaitTimeRand_s{};
    // static_param at offset 0x58
    const float* mNoticeTerrorLevel_s{};
    // static_param at offset 0x60
    const float* mNoticeWorryRange_s{};

    /// Whether the "AutoAim" attention client was enabled when this action was entered.
    /* 0x68 */ bool mAutoAimEnabled{};
    /// Whether the "AutoAimHidden" attention client was enabled when this action was entered.
    /* 0x69 */ bool mAutoAimHiddenEnabled{};

    /// How long the actor should keep hiding while waiting.
    /* 0x6c */ ksys::Timer mWaitTimer;
};
KSYS_CHECK_SIZE_NX150(OctarockServiceHideWait, 0x78);

}  // namespace uking::ai
