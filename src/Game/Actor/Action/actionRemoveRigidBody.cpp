#include "Game/Actor/Action/actionRemoveRigidBody.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

RemoveRigidBody::RemoveRigidBody(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RemoveRigidBody::~RemoveRigidBody() = default;

bool RemoveRigidBody::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RemoveRigidBody::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);

    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    if (auto* cc = physics->getCharacterController())
        cc->removeFromWorld();

    auto* body_set = physics->findBodyGroupByName(uking::act::getStr_Body());
    if (!body_set)
        return;

    if (*mChangeLayer_s) {
        for (s32 i = 0; i < body_set->getRigidBodies().size(); ++i) {
            if (auto* body = body_set->getRigidBodies()[i])
                body->setContactLayer(ksys::phys::ContactLayer::EntityNoHit);
        }
    } else {
        body_set->removeFromWorld();
    }
}

void RemoveRigidBody::leave_() {
    ksys::act::ai::Action::leave_();
}

void RemoveRigidBody::loadParams_() {
    getStaticParam(&mChangeLayer_s, "ChangeLayer");
}

void RemoveRigidBody::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
