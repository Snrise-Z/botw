#include "Game/Actor/Action/actionAnimalFollow.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AnimalFollow::AnimalFollow(const InitArg& arg) : HorseFollowBase(arg) {}

AnimalFollow::~AnimalFollow() = default;

bool AnimalFollow::init_(sead::Heap* heap) {
    return HorseFollowBase::init_(heap);
}

void AnimalFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return;
    }
    rideable->mASController.clearRequestedAS(false);
    HorseFollowBase::enter_(params);
}

void AnimalFollow::leave_() {
    HorseFollowBase::leave_();
}

void AnimalFollow::loadParams_() {
    HorseFollowBase::loadParams_();
    getStaticParam(&mDistanceKept_s, "DistanceKept");
}

void AnimalFollow::calc_() {
    HorseFollowBase::calc_();
}

// NON_MATCHING: The compiler swaps the two link operands and inverts the null test.
ksys::act::BaseProcLink* AnimalFollow::getLeaderLink() {
    auto* link = ai::getEnemyTargetLink(mActor);
    return link ? link : &ai::sEmptyTargetLink;
}

f32 AnimalFollow::getDistanceKept() {
    return *mDistanceKept_s;
}

}  // namespace uking::action
