#include "Game/Actor/Action/actionPlayASForAnimalUnit.h"

#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PlayASForAnimalUnit::PlayASForAnimalUnit(const InitArg& arg) : ForkAnimalASPlay(arg) {}

PlayASForAnimalUnit::~PlayASForAnimalUnit() = default;

bool PlayASForAnimalUnit::init_(sead::Heap* heap) {
    return ForkAnimalASPlay::init_(heap);
}

void PlayASForAnimalUnit::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAnimalASPlay::enter_(params);
}

void PlayASForAnimalUnit::leave_() {
    ForkAnimalASPlay::leave_();
}

void PlayASForAnimalUnit::loadParams_() {
    ForkAnimalASPlay::loadParams_();
}

void PlayASForAnimalUnit::calc_() {
    ForkAnimalASPlay::calc_();

    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    auto* rideable = mActor->getRideableUnchecked();
    if (!as_list || !cc || !rideable)
        return setFailed();

    uking::act::updateAnimalMotionFromAS(rideable, as_list, cc);
}

}  // namespace uking::action
