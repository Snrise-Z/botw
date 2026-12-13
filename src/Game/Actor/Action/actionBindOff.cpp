#include "Game/Actor/Action/actionBindOff.h"
#include "Game/Actor/actEventBindUnit.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BindOff::BindOff(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BindOff::~BindOff() = default;

bool BindOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BindOff::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* unit = *static_cast<uking::EventBindUnit**>(mEventBindUnit_a);
    if (sead::IsDerivedFrom<uking::EventBindUnit>(unit) && unit->mModelBindInfo) {
        mActor->clearModelBindInfo(unit->mModelBindInfo);
        unit->mModelBindInfo = nullptr;
    }
    setFinished();
}

void BindOff::leave_() {
    ksys::act::ai::Action::leave_();
}

void BindOff::loadParams_() {
    getAITreeVariable(&mEventBindUnit_a, "EventBindUnit");
}

void BindOff::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
