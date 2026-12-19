#include "Game/Actor/Horse/Action/actionHorseReinsBindAction.h"

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Horse/actHorseReins.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseReinsBindAction::HorseReinsBindAction(const InitArg& arg) : HorseReinsDefaultAction(arg) {}

HorseReinsBindAction::~HorseReinsBindAction() = default;

bool HorseReinsBindAction::init_(sead::Heap* heap) {
    return HorseReinsDefaultAction::init_(heap);
}

void HorseReinsBindAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* reins = sead::DynamicCast<uking::act::HorseReins>(mActor)) {
        auto* horse = sead::DynamicCast<uking::act::HorseBase>(
            sead::DynamicCast<ksys::act::Actor>(mHorse_d->getProc(nullptr, nullptr)));
        if (horse) {
            auto* rider = sead::DynamicCast<ksys::act::Actor>(mRider_d->getProc(nullptr, nullptr));
            reins->mAttachedActorLink.acquire(rider, false);
            uking::act::setEquipmentOwnerHorseMaybe(reins, horse);
            reins->mFlags.changeBit(0, *mIsLeftBind_d);
            reins->mFlags.changeBit(1, *mIsRightBind_d);
            if (!horse->mReinsLink.hasProc())
                horse->mHorseFlags.setBitOn(5);
        }
    }
    HorseReinsDefaultAction::enter_(params);
}

void HorseReinsBindAction::leave_() {
    if (auto* reins = sead::DynamicCast<uking::act::HorseReins>(mActor)) {
        reins->mAttachedActorLink.acquire(nullptr, false);
        auto* horse = sead::DynamicCast<uking::act::HorseBase>(
            uking::act::getEquipmentOwnerHorseMaybe(reins));
        if (!horse || !horse->isReinsActor(reins))
            uking::act::setEquipmentOwnerHorseMaybe(reins, nullptr);
    }
    HorseReinsDefaultAction::leave_();
}

void HorseReinsBindAction::loadParams_() {
    HorseReinsDefaultAction::loadParams_();
    getDynamicParam(&mIsLeftBind_d, "IsLeftBind");
    getDynamicParam(&mIsRightBind_d, "IsRightBind");
    getDynamicParam(&mRider_d, "Rider");
    getDynamicParam(&mHorse_d, "Horse");
}

void HorseReinsBindAction::calc_() {
    HorseReinsDefaultAction::calc_();
}

}  // namespace uking::action
