#pragma once

#include "Game/Actor/AI/aiSleepNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StalEnemySleep : public SleepNormal {
    SEAD_RTTI_OVERRIDE(StalEnemySleep, SleepNormal)
public:
    explicit StalEnemySleep(const InitArg& arg);
    ~StalEnemySleep() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool shouldWakeUp() override;
    ksys::act::AwarenessSource* findNoticeTarget(s32* out_sensor) override;
    void setNoticeTarget(s32 sensor, ksys::act::AwarenessSource* source) override;
    bool getNoticeTargetPos(sead::Vector3f* out) override;

    // static_param at offset 0x60
    const bool* mUseAwarenessWakeUp_s{};
    // static_param at offset 0x68
    const bool* mUseNoticeActiveWakeUp_s{};

    sead::Vector3f mNoticeTargetPos = sead::Vector3f::zero;
    bool mCheckVisibilityOnWakeUp{};
};
KSYS_CHECK_SIZE_NX150(StalEnemySleep, 0x80);

}  // namespace uking::ai
