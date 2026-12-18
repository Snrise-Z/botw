#include "Game/Actor/AI/aiRemainsWindRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::ai {

RemainsWindRoot::RemainsWindRoot(const InitArg& arg) : RemainsRoot(arg) {}

RemainsWindRoot::~RemainsWindRoot() = default;

bool RemainsWindRoot::init_(sead::Heap* heap) {
    return RemainsRoot::init_(heap);
}

void RemainsWindRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    RemainsRoot::enter_(params);
}

bool RemainsWindRoot::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    if (!RemainsRoot::reenter_(other, true))
        return false;

    // The type check is on RemainsRoot, not on RemainsWindRoot, as in the original.
    auto* other_root = static_cast<RemainsWindRoot*>(sead::DynamicCast<RemainsRoot>(other));
    if (!other_root)
        return false;

    mIsChallengeChild = other_root->mIsChallengeChild;
    return true;
}

void RemainsWindRoot::calc_() {
    RemainsRoot::calc_();
    updateChildAction(false);
}

void RemainsWindRoot::leave_() {
    RemainsRoot::leave_();
}

void RemainsWindRoot::loadParams_() {
    RemainsRoot::loadParams_();
}

void RemainsWindRoot::setupRailMove() {
    if (ksys::gdt::getFlag_Wind_Relic_BattleStart(false) || hasPendingChildChange())
        return;

    RemainsRoot::setupRailMove();
}

void RemainsWindRoot::updateChildAction(bool onEnter) {
    // The remains that were placed outside of the main field never enter the battle child.
    if (mIsFar) {
        if (!isCurrentChild("通常行動"))
            changeToNormalAction();
        return;
    }

    if (ksys::gdt::getFlag_Wind_Relic_BattleStart(false)) {
        if (onEnter || !mIsChallengeChild)
            changeToChallenge();
    } else if (onEnter || mIsChallengeChild) {
        changeToNormalAction();
    }
}

void RemainsWindRoot::changeToNormalAction() {
    mIsChallengeChild = false;
    RemainsRoot::changeToNormalAction();
}

void RemainsWindRoot::changeToChallenge() {
    mIsChallengeChild = true;
    changeChild("遺物チャレンジ中");
}

}  // namespace uking::ai
