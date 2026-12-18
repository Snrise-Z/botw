#include "Game/Actor/Action/actionDemoChangeEntityNoHit.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

DemoChangeEntityNoHit::DemoChangeEntityNoHit(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoChangeEntityNoHit::~DemoChangeEntityNoHit() = default;

bool DemoChangeEntityNoHit::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DemoChangeEntityNoHit::oneShot_() {
    auto* instance_set = mActor->getPhysics();
    if (!instance_set)
        return false;

    auto* body_set = instance_set->findBodyGroupByName(uking::act::getStr_Body());
    if (!body_set)
        return true;

    for (s32 i = 0; i < body_set->getRigidBodies().size(); ++i) {
        auto* body = body_set->getRigidBody(i);
        if (!body)
            continue;

        if (*mSetMotionType_s == 0)
            instance_set->resetRigidBodyParam(body);
        else
            body->setContactLayer(ksys::phys::ContactLayer::EntityNoHit);

        // Only the defined motion types can be applied.
        if (static_cast<u32>(*mSetMotionType_s) <=
            static_cast<u32>(ksys::phys::MotionType::Keyframed)) {
            body->changeMotionType(static_cast<ksys::phys::MotionType>(*mSetMotionType_s));
        }
    }

    return true;
}

void DemoChangeEntityNoHit::loadParams_() {
    getStaticParam(&mSetMotionType_s, "SetMotionType");
    getStaticParam(&mIsNoHit_s, "IsNoHit");
}

}  // namespace uking::action
