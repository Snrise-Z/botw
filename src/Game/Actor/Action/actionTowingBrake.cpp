#include "Game/Actor/Action/actionTowingBrake.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

TowingBrake::TowingBrake(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TowingBrake::~TowingBrake() = default;

bool TowingBrake::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TowingBrake::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* as_list = getActor()->getASList();
    // The first argument is ignored by ASList::isObjectState. Object state flag 10 is set while
    // the sand seal's ground material is soil or sand, which selects the sand-swimming animation.
    if (as_list->isObjectState(0x42, 10))
        playAS("Swim", true, 0, 0, -1.0f);
    else
        playAS("Swim_Ground", false, 0, 0, -1.0f);
}

void TowingBrake::leave_() {
    ksys::act::ai::Action::leave_();
}

void TowingBrake::loadParams_() {}

void TowingBrake::calc_() {
    auto* as_list = getActor()->getASList();

    if (as_list->isObjectState(0x42, 10) && as_list->getCurrentASName(0, 0) == "Swim_Ground") {
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Swim", 0, 0, true);
        return;
    }

    if (as_list->isObjectState(0x42, 10))
        return;

    if (as_list->getCurrentASName(0, 0) == "Swim")
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Swim_Ground", 0, 0, true);
}

}  // namespace uking::action
