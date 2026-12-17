#include "Game/Actor/Action/actionRemoveSensor.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

RemoveSensor::RemoveSensor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RemoveSensor::~RemoveSensor() = default;

bool RemoveSensor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RemoveSensor::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    ksys::act::removeRigidBodiesFromWorld(actor);

    if (auto* damage_mgr = sead::DynamicCast<uking::act::DamageMgr>(actor->getDamageMgr()))
        damage_mgr->mCounterFlags &= ~1u;
}

void RemoveSensor::leave_() {
    if (*mAddSensorOnLeave_s)
        ksys::act::addRigidBodiesToWorld(mActor);
}

void RemoveSensor::loadParams_() {
    getStaticParam(&mAddSensorOnLeave_s, "AddSensorOnLeave");
}

void RemoveSensor::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
