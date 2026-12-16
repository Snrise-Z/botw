#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseGoToEatAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseGoToEatAI, ksys::act::ai::Ai)
public:
    explicit HorseGoToEatAI(const InitArg& arg);
    ~HorseGoToEatAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mTimeoutFrame_s{};
    // dynamic_param at offset 0x40
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x48: how long the horse has been walking towards the eat target.
    f32 mTimer{};
    // 0x4c: id of the eat target that was acquired on enter, or -1.
    u32 mTargetActorId = static_cast<u32>(-1);
};
KSYS_CHECK_SIZE_NX150(HorseGoToEatAI, 0x50);

}  // namespace uking::ai
