#include "Game/Actor/Action/actionForkTogglePriestBossFreeMoving.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkTogglePriestBossFreeMoving::ForkTogglePriestBossFreeMoving(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkTogglePriestBossFreeMoving::~ForkTogglePriestBossFreeMoving() = default;

void ForkTogglePriestBossFreeMoving::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::act::setPriestBossFreeMoving(*mSetFreeMoving_s, mActor);
    mFlags.set(Flag::Changeable);
    setFinished();
}

void ForkTogglePriestBossFreeMoving::loadParams_() {
    getStaticParam(&mSetFreeMoving_s, "SetFreeMoving");
}

}  // namespace uking::action
