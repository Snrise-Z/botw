#include "Game/Actor/Action/actionPlayASForAnimalUnitRestricted.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PlayASForAnimalUnitRestricted::PlayASForAnimalUnitRestricted(const InitArg& arg)
    : PlayASForAnimalUnit(arg) {}

PlayASForAnimalUnitRestricted::~PlayASForAnimalUnitRestricted() = default;

bool PlayASForAnimalUnitRestricted::init_(sead::Heap* heap) {
    return PlayASForAnimalUnit::init_(heap);
}

void PlayASForAnimalUnitRestricted::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForAnimalUnit::enter_(params);
}

void PlayASForAnimalUnitRestricted::leave_() {
    PlayASForAnimalUnit::leave_();
}

void PlayASForAnimalUnitRestricted::loadParams_() {
    PlayASForAnimalUnit::loadParams_();
}

void PlayASForAnimalUnitRestricted::calc_() {
    PlayASForAnimalUnit::calc_();
}

void PlayASForAnimalUnitRestricted::updateChangeableTimer() {
    auto* as_list = mActor->getASList();
    if (as_list->invokeSequenceCallback(22, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                        true))
        mFlags.reset(Flag::Changeable);
    else
        ForkAnimalASPlay::updateChangeableTimer();
}

}  // namespace uking::action
