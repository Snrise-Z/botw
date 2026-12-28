#include "Game/Actor/AI/aiAssassinBossLastAttack.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

AssassinBossLastAttack::AssassinBossLastAttack(const InitArg& arg)
    : AssassinBossIronBallAttack(arg) {}

AssassinBossLastAttack::~AssassinBossLastAttack() = default;

bool AssassinBossLastAttack::init_(sead::Heap* heap) {
    return AssassinBossIronBallAttack::init_(heap);
}

void AssassinBossLastAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isAnyAssassinBossPartsActorMagneGrabbed(this))
        changeChild("攻撃失敗", params);
    else if (areAssassinBossPartsActorsReadyMaybe(this))
        changeChild("攻撃予兆", params);
    else
        changeChild("準備完了待ち", params);
}

void AssassinBossLastAttack::calc_() {
    auto* child = getCurrentChild();
    if ((isCurrentChild("準備完了待ち") || isCurrentChild("攻撃予兆")) &&
        isAnyAssassinBossPartsActorMagneGrabbed(this)) {
        changeChild("攻撃失敗");
        return;
    }

    if (isCurrentChild("攻撃")) {
        AssassinBossIronBallAttack::calc_();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("準備完了待ち"))
            setFailed();
        else
            changeChild("攻撃");
        return;
    }

    if (child->isChangeable() && isCurrentChild("準備完了待ち") &&
        areAssassinBossPartsActorsReadyMaybe(this)) {
        changeChild("攻撃予兆");
    }
}

void AssassinBossLastAttack::leave_() {
    AssassinBossIronBallAttack::leave_();
}

void AssassinBossLastAttack::loadParams_() {
    AssassinBossIronBallAttack::loadParams_();
}

}  // namespace uking::ai
