#include "Game/Actor/Action/actionElectricParalysis.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actCombatActor.h"

namespace uking::action {

ElectricParalysis::ElectricParalysis(const InitArg& arg) : StopBase(arg) {}

ElectricParalysis::~ElectricParalysis() = default;

bool ElectricParalysis::init_(sead::Heap* heap) {
    return StopBase::init_(heap);
}

void ElectricParalysis::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);

    if (mASName_s.isEmpty())
        return;

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

void ElectricParalysis::leave_() {
    StopBase::leave_();
}

void ElectricParalysis::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void ElectricParalysis::calc_() {
    StopBase::calc_();

    if (auto* combat_actor = sead::DynamicCast<uking::act::CombatActor>(mActor)) {
        // Element state 4 is the electric one; the action ends once the actor leaves it.
        if (!combat_actor->hasElementState(4))
            setFinished();
    }
}

}  // namespace uking::action
