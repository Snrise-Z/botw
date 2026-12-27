#pragma once

#include "Game/Actor/AI/aiSwitchAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwitchDistance : public SwitchAI {
    SEAD_RTTI_OVERRIDE(SwitchDistance, SwitchAI)
public:
    explicit SwitchDistance(const InitArg& arg);
    ~SwitchDistance() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool isSignalOn() override;
    bool shouldTurnOn() override;
    bool shouldTurnOff() override;
    bool isTurnOnFinished() override;
    bool isTurnOffFinished() override;

    // static_param at offset 0x38
    const float* mOnDis_s{};
    // static_param at offset 0x40
    const float* mOffsetDis_s{};
    // static_param at offset 0x48
    const bool* mChangeSeq_s{};

private:
    f32 getPlayerDistance() const;
};
KSYS_CHECK_SIZE_NX150(SwitchDistance, 0x50);

}  // namespace uking::ai
