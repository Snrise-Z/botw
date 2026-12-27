#include "Game/Actor/Action/actionPlayerWarpEffectValueSetter.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::action {

PlayerWarpEffectValueSetter::PlayerWarpEffectValueSetter(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

PlayerWarpEffectValueSetter::~PlayerWarpEffectValueSetter() = default;

bool PlayerWarpEffectValueSetter::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

inline void PlayerWarpEffectValueSetter::updateEffectValue() {
    const f32 value = sead::Mathf::clamp(mTimer.value / mDuration, 0.0f, 1.0f);
    if (auto* player = uking::act::PlayerInfo::instance()->getPlayer()) {
        if (*mChangeType_d == 0)
            player->setWarpEffectValue(value);
        else
            player->setWarpEffectValue(1.0f - value);
    }
}

void PlayerWarpEffectValueSetter::enter_(ksys::act::ai::InlineParamPack* params) {
    mDuration = *mSetFrame_d > 0.0f ? *mSetFrame_d : 1.0f;
    mTimer.reset(mDuration);
    updateEffectValue();
}

void PlayerWarpEffectValueSetter::leave_() {
    ksys::act::ai::Action::leave_();
}

void PlayerWarpEffectValueSetter::loadParams_() {
    getDynamicParam(&mChangeType_d, "ChangeType");
    getDynamicParam(&mSetFrame_d, "SetFrame");
}

void PlayerWarpEffectValueSetter::calc_() {
    if (isFinished() || isFailed())
        return;

    mTimer.update();
    updateEffectValue();
    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
}

}  // namespace uking::action
