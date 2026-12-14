#include "Game/Actor/Action/actionHorseFollow.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseFollow::HorseFollow(const InitArg& arg) : HorseFollowBase(arg) {}

HorseFollow::~HorseFollow() = default;

bool HorseFollow::init_(sead::Heap* heap) {
    return HorseFollowBase::init_(heap);
}

void HorseFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseFollowBase::enter_(params);

    if (auto* rideable = mActor->getRideable())
        rideable->mFlags &= ~0x200000u;
}

void HorseFollow::leave_() {
    HorseFollowBase::leave_();

    if (auto* rideable = mActor->getRideable())
        rideable->mFlags &= ~0x200000u;
}

void HorseFollow::onRequestGear(const s32* gear) {
    auto* rideable = mActor->getRideable();
    if (!rideable)
        return;

    if (*gear == 0)
        rideable->mFlags.setBitOn(21);
    else
        rideable->mFlags.setBitOff(21);
}

void HorseFollow::loadParams_() {
    HorseFollowBase::loadParams_();
    getDynamicParam(&mDistanceKept_d, "DistanceKept");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void HorseFollow::calc_() {
    HorseFollowBase::calc_();
}

f32 HorseFollow::getDistanceKept() {
    return *mDistanceKept_d;
}

ksys::act::BaseProcLink* HorseFollow::getLeaderLink() {
    return mTargetActor_d;
}

}  // namespace uking::action
