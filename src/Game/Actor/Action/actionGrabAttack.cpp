#include "Game/Actor/Action/actionGrabAttack.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GrabAttack::GrabAttack(const InitArg& arg) : Grab(arg) {}

GrabAttack::~GrabAttack() = default;

void GrabAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body =
            mActor->findPhysicsBodyByName(act::getStr_Atk().cstr(), mAtRigidBodyName_s.cstr())) {
        act::addAttackRigidBodyToWorld(body, nullptr);
        act::setBodyContactLayerSensorNoHit(body, nullptr);
    }
    mGrabbedChild = false;
    Grab::enter_(params);
}

void GrabAttack::leave_() {
    if (auto* body =
            mActor->findPhysicsBodyByName(act::getStr_Atk().cstr(), mAtRigidBodyName_s.cstr())) {
        act::removeAttackRigidBodyFromWorld(body);
    }

    if (sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcChild()))
        mActor->resetConnectedCalcChild(false);
    Grab::leave_();
}

void GrabAttack::loadParams_() {
    Grab::loadParams_();
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAtRigidBodyName_s, "AtRigidBodyName");
}

void GrabAttack::calc_() {
    Grab::calc_();
}

void GrabAttack::playGrabAS() {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

bool GrabAttack::canGrabTarget() {
    return true;
}

}  // namespace uking::action
