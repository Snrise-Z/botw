#include "Game/Actor/AI/aiLynelArrowAttackSelectBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

LynelArrowAttackSelectBase::LynelArrowAttackSelectBase(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

LynelArrowAttackSelectBase::~LynelArrowAttackSelectBase() = default;

bool LynelArrowAttackSelectBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelArrowAttackSelectBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if ((*mLynelAIFlags_a & cFlagShootUpward) != 0)
        changeToShootUpwardChild(params);
    else if (isNormalShootTargetState())
        changeChild("通常撃ち", params);
    else
        changeToShootUpwardChild(params);
}

void LynelArrowAttackSelectBase::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LynelArrowAttackSelectBase::loadParams_() {
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
}

void LynelArrowAttackSelectBase::calc_() {}

bool LynelArrowAttackSelectBase::isNormalShootTargetState() const {
    return (getEnemyTargetStateMaybe(mActor) | 1) == 3;
}

void LynelArrowAttackSelectBase::changeToShootUpwardChild(ksys::act::ai::InlineParamPack* params) {
    *mLynelAIFlags_a |= cFlagShootUpward;
    changeChild("上空撃ち", params);
}

}  // namespace uking::ai
