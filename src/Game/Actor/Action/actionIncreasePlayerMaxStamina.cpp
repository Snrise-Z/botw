#include "Game/Actor/Action/actionIncreasePlayerMaxStamina.h"

#include "Game/Actor/Player/actIPlayer.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

IncreasePlayerMaxStamina::IncreasePlayerMaxStamina(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

IncreasePlayerMaxStamina::~IncreasePlayerMaxStamina() = default;

bool IncreasePlayerMaxStamina::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void IncreasePlayerMaxStamina::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!act::PlayerInfo::instance()) {
        setFailed();
        return;
    }

    const s32 value = *mValue_d;
    const bool is_move_center = *mIsMoveCenter_d;

    // Every unit of Value adds 200 points (a fifth of a stamina wheel) to the maximum.
    const f32 stamina_max = static_cast<f32>(
        static_cast<s32>(act::PlayerInfo::instance()->getStaminaMax()) + value * 200);
    act::PlayerInfo::instance()->setStaminaMax(stamina_max);

    if (auto* player = act::PlayerInfo::instance()->getPlayer()) {
        if (auto* iplayer = player->getIPlayer())
            iplayer->updateArmorEffects();
    }

    act::PlayerInfo::instance()->setStaminaCurrentMax(act::PlayerInfo::instance()->getMaxStamina());
    act::startStaminaGaugeUpDemo(value >= 0, is_move_center);
    ui::updateStaminaAndMax(act::PlayerInfo::instance()->getStaminaCurrentMax(),
                            act::PlayerInfo::instance()->getMaxStamina(), 2000.0f);
}

void IncreasePlayerMaxStamina::leave_() {
    ksys::act::ai::Action::leave_();
}

void IncreasePlayerMaxStamina::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mIsMoveCenter_d, "IsMoveCenter");
}

void IncreasePlayerMaxStamina::calc_() {
    if (isFinished())
        return;
    if (isFailed())
        return;

    if (act::isGaugeUpDemoFinishedMaybe())
        setFinished();
}

}  // namespace uking::action
