#include "Game/Actor/AI/aiAssassinMiddleAzitoDlcRoot.h"

#include "Game/Actor/AI/aiIsRemainsLithographBallAoCActorFilter.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::ai {

namespace {

/// Game data flag that is set once the assassin has grabbed the ancient ball.
const sead::FixedSafeString<64> sAncientBallGrabbedFlagName{
    "BalladOfHeroGerudo_AssasinGrabAncientBall"};
/// Child that searches for the suspicious object (the ancient ball).
const sead::FixedSafeString<32> sSuspiciousObjectFoundChildName{"不審物発見"};

}  // namespace

AssassinMiddleAzitoDlcRoot::AssassinMiddleAzitoDlcRoot(const InitArg& arg)
    : AssassinMiddleAzitoRoot(arg) {}

AssassinMiddleAzitoDlcRoot::~AssassinMiddleAzitoDlcRoot() = default;

bool AssassinMiddleAzitoDlcRoot::init_(sead::Heap* heap) {
    return AssassinMiddleAzitoRoot::init_(heap);
}

void AssassinMiddleAzitoDlcRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    AssassinMiddleAzitoRoot::enter_(params);
}

void AssassinMiddleAzitoDlcRoot::calc_() {
    AssassinMiddleAzitoRoot::calc_();

    if (isCurrentChild(sSuspiciousObjectFoundChildName))
        return;

    auto* manager = ksys::gdt::Manager::instance();
    if (!manager)
        return;

    bool grabbed = false;
    manager->getParam().get().getBool(&grabbed, sAncientBallGrabbedFlagName);
    if (!grabbed)
        return;

    manager->setBool(false, sAncientBallGrabbedFlagName);
}

void AssassinMiddleAzitoDlcRoot::leave_() {
    AssassinMiddleAzitoRoot::leave_();
}

void AssassinMiddleAzitoDlcRoot::loadParams_() {
    AssassinMiddleAzitoRoot::loadParams_();
}

bool AssassinMiddleAzitoDlcRoot::findNoticedTarget(TargetInfo* target, NextState& next) {
    IsRemainsLithographBallAoCActorFilter filter;

    if (GuardHomePosNormal::findNoticedTarget(target, next))
        return true;

    return findReachableNoticedTarget(&filter, target);
}

}  // namespace uking::ai
