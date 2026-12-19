#include "Game/Actor/Action/actionAtOnWaitNoHitRope.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

AtOnWaitNoHitRope::AtOnWaitNoHitRope(const InitArg& arg) : AtOnWait(arg) {}

AtOnWaitNoHitRope::~AtOnWaitNoHitRope() = default;

bool AtOnWaitNoHitRope::init_(sead::Heap* heap) {
    return AtOnWait::init_(heap);
}

void AtOnWaitNoHitRope::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = getActor()->getRigidBodyByName(uking::act::getStr_Atk().cstr()))
        body->enableContactLayer(ksys::phys::ContactLayer::SensorRope);

    AtOnWait::enter_(params);
}

void AtOnWaitNoHitRope::leave_() {
    AtOnWait::leave_();
}

void AtOnWaitNoHitRope::loadParams_() {
    AtOnWait::loadParams_();
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
}

void AtOnWaitNoHitRope::calc_() {
    AtOnWait::calc_();
}

}  // namespace uking::action
