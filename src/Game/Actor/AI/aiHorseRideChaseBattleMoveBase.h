#pragma once

#include "Game/Actor/AI/aiMessageReceiverHorseRideChaseFail.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRideChaseBattleMoveBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseRideChaseBattleMoveBase, ksys::act::ai::Ai)
public:
    explicit HorseRideChaseBattleMoveBase(const InitArg& arg);
    ~HorseRideChaseBattleMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Returns the distance zone to the enemy target: 0 when the target is further along the
    /// actor's front axis than the speed-up distance, 2 when it is closer than the slow-down
    /// distance, 1 when it is in between, and 3 when the actor has no enemy target.
    s32 getTargetDistanceZone();

    virtual void changeGear(s32 gear);
    virtual void changeToDefaultAction();
    virtual bool isInDefaultAction() const;

    // static_param at offset 0x38
    const float* mSlowDownDist_s{};
    // static_param at offset 0x40
    const float* mSpeedUpDist_s{};
    // static_param at offset 0x48
    const float* mBaseDist_s{};
    // static_param at offset 0x50
    const float* mOutDist_s{};
    // 0x58: receives the message telling the rider that the chase failed.
    MessageReceiverHorseRideChaseFail mFailReceiver;
};
KSYS_CHECK_SIZE_NX150(HorseRideChaseBattleMoveBase, 0x90);

}  // namespace uking::ai
