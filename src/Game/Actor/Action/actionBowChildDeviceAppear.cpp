#include "Game/Actor/Action/actionBowChildDeviceAppear.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

BowChildDeviceAppear::BowChildDeviceAppear(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BowChildDeviceAppear::~BowChildDeviceAppear() = default;

bool BowChildDeviceAppear::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BowChildDeviceAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    mHasLaunched = false;
    playAS("InitClose", true, 0, 0, -1.0f);

    if (auto* body = mActor->getMainBody())
        body->setContactNone();
    if (auto* body = mActor->getTgtBody())
        body->setContactNone();
}

void BowChildDeviceAppear::leave_() {
    if (auto* body = mActor->getMainBody())
        body->setContactNone();
    if (auto* body = mActor->getTgtBody())
        body->setContactNone();
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->sub_7100D90F60(false);
}

void BowChildDeviceAppear::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mEndTime_s, "EndTime");
}

void BowChildDeviceAppear::calc_() {
    if (mHasLaunched) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon())
            setFinished();
        return;
    }

    mTimer.reset(*mEndTime_s);
    if (auto* body = mActor->getMainBody()) {
        sead::Vector3f vel;
        vel = mActor->getMtx().getBase(0);
        vel.normalize();
        vel *= *mInitSpeed_s;
        body->setLinearVelocity(vel);
        body->setGravityFactor(0.0f);
    }

    mHasLaunched = true;
    mActor->xlinkEventOn(0x19, true, false);
}

}  // namespace uking::action
