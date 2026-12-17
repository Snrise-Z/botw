#include "Game/Actor/Action/actionAtAndBodyOnWait.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"

namespace uking::action {

AtAndBodyOnWait::AtAndBodyOnWait(const InitArg& arg) : AtOnWait(arg) {}

AtAndBodyOnWait::~AtAndBodyOnWait() = default;

bool AtAndBodyOnWait::init_(sead::Heap* heap) {
    return AtOnWait::init_(heap);
}

void AtAndBodyOnWait::enter_(ksys::act::ai::InlineParamPack* params) {
    AtOnWait::enter_(params);

    auto* body = findBodyRigidBody(mBodyName_s);
    if (!body)
        return;

    if (!body->isAddedToWorld())
        body->setTransform(mActor->getMtx(), ksys::phys::PropagateToLinkedMotions(true));

    body->addToWorld();
}

void AtAndBodyOnWait::leave_() {
    AtOnWait::leave_();

    if (auto* body = findBodyRigidBody(mBodyName_s))
        body->removeFromWorld();
}

void AtAndBodyOnWait::loadParams_() {
    AtOnWait::loadParams_();
    getStaticParam(&mBodyName_s, "BodyName");
}

void AtAndBodyOnWait::calc_() {
    AtOnWait::calc_();
}

ksys::phys::RigidBody* AtAndBodyOnWait::findBodyRigidBody(const sead::SafeString& name) {
    auto* body_set = mActor->getRigidBodyByName(uking::act::getStr_Body().cstr());
    if (!body_set)
        return nullptr;

    auto& bodies = body_set->getRigidBodies();
    for (s32 i = 0; i < bodies.size(); ++i) {
        auto* body = bodies[i];
        if (body != nullptr && body->getHkBodyName().compare(name) == 0)
            return body;
    }

    return nullptr;
}

}  // namespace uking::action
