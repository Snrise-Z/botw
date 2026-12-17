#include "Game/Actor/AI/aiAssassinMiddleDlcGrabAdapter.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::ai {

// The actor this adapter couples itself to: the ancient ball from the Champion's Ballad DLC.
static sead::FixedSafeString<64> sAncientBallActorName("DgnObj_RemainsLithograghBall_AoC");
// Set once the ancient ball has been grabbed.
static sead::FixedSafeString<64>
    sAncientBallGrabbedFlagName("BalladOfHeroGerudo_AssasinGrabAncientBall");

AssassinMiddleDlcGrabAdapter::AssassinMiddleDlcGrabAdapter(const InitArg& arg)
    : TargetActorGrabAdapter(arg) {}

AssassinMiddleDlcGrabAdapter::~AssassinMiddleDlcGrabAdapter() = default;

bool AssassinMiddleDlcGrabAdapter::init_(sead::Heap* heap) {
    return TargetActorGrabAdapter::init_(heap);
}

void AssassinMiddleDlcGrabAdapter::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorGrabAdapter::enter_(params);
    mIsGrabbingAncientBall = false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    if (accessor.getName() == sAncientBallActorName)
        mIsGrabbingAncientBall = true;
}

void AssassinMiddleDlcGrabAdapter::calc_() {
    TargetActorGrabAdapter::calc_();
}

void AssassinMiddleDlcGrabAdapter::leave_() {
    TargetActorGrabAdapter::leave_();

    if (!mIsGrabbingAncientBall)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    if (accessor.hasProc())
        return;

    if (auto* mgr = ksys::gdt::Manager::instance())
        mgr->setBool(true, sAncientBallGrabbedFlagName);
}

void AssassinMiddleDlcGrabAdapter::loadParams_() {
    TargetActorGrabAdapter::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
