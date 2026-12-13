#pragma once

#include "Game/Actor/Action/actionPlayASForAnimalUnit.h"
#include "Game/Actor/actMessageSenderEnemyNotice.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class AlertNearbyEnemies : public PlayASForAnimalUnit {
    SEAD_RTTI_OVERRIDE(AlertNearbyEnemies, PlayASForAnimalUnit)
public:
    explicit AlertNearbyEnemies(const InitArg& arg);
    ~AlertNearbyEnemies() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x60
    const float* mAlertRange_s{};
    // static_param at offset 0x68
    const float* mAlertTime_s{};
    // static_param at offset 0x70
    const float* mNoiseLevel_s{};
    // static_param at offset 0x78
    const bool* mUseNoise_s{};
    // 0x80
    uking::act::MessageSenderEnemyNotice mMessageSender;
    // 0xd8
    ksys::Timer mAlertTimer{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(AlertNearbyEnemies, 0xe8);

}  // namespace uking::action
