#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

class SleepNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SleepNormal, ksys::act::ai::Ai)
public:
    explicit SleepNormal(const InitArg& arg);
    ~SleepNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    virtual void changeToWakeUp();
    virtual void changeToWait();
    virtual bool shouldWakeUp();
    virtual ksys::act::AwarenessSource* findNoticeTarget(s32* out_sensor);
    virtual void setNoticeTarget(s32 sensor, ksys::act::AwarenessSource* source);
    virtual bool getNoticeTargetPos(sead::Vector3f* out);

    // static_param at offset 0x38
    const float* mAwakeDelayTime_s{};
    // static_param at offset 0x40
    const bool* mIsAwakenByHearing_s{};
    // static_param at offset 0x48
    const bool* mIsWaitAfterAwaken_s{};

    /// Whether any awareness sensor was enabled before this AI disabled them.
    // 0x50
    bool mWasAnySensorEnabled{};
    /// Whether the sight sensor was enabled before this AI disabled it.
    // 0x51
    bool mWasSightSensorEnabled{};
    /// Set once a notice target has been recorded with setNoticeTarget().
    // 0x52
    bool mHasNoticeTarget{};
    /// Counts down to zero after a notice target has been recorded; the actor wakes up when it
    /// reaches zero.
    // 0x54
    ksys::Timer mAwakeTimer;
};
KSYS_CHECK_SIZE_NX150(SleepNormal, 0x60);

}  // namespace uking::ai
