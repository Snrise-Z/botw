#include "Game/Actor/Action/actionWaterSurfaceModelOnly.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

WaterSurfaceModelOnly::WaterSurfaceModelOnly(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaterSurfaceModelOnly::~WaterSurfaceModelOnly() = default;

bool WaterSurfaceModelOnly::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaterSurfaceModelOnly::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    as_list->startAnimationMaybe(-1.0f, -1.0f, "Flow", 0, 0, true);
    as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setRate, *mFlowSpeedFactor_m);
}

void WaterSurfaceModelOnly::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaterSurfaceModelOnly::loadParams_() {
    getMapUnitParam(&mFlowSpeedFactor_m, "FlowSpeedFactor");
}

void WaterSurfaceModelOnly::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
