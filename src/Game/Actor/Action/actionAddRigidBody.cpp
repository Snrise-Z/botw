#include "Game/Actor/Action/actionAddRigidBody.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

AddRigidBody::AddRigidBody(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AddRigidBody::~AddRigidBody() = default;

bool AddRigidBody::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AddRigidBody::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void AddRigidBody::leave_() {
    ksys::act::ai::Action::leave_();
}

void AddRigidBody::loadParams_() {
    getStaticParam(&mResetLayer_s, "ResetLayer");
}

void AddRigidBody::calc_() {
    mFlags.set(Flag::Changeable);

    auto* physics = mActor->getPhysics();
    if (!physics)
        return;

    if (auto* cc = physics->getCharacterController())
        cc->addToWorld();

    auto* group = physics->findBodyGroupByName(uking::act::getStr_Body());
    if (!group)
        return;

    if (*mResetLayer_s) {
        for (s32 i = 0; i < group->getRigidBodies().size(); ++i) {
            auto* body = group->getRigidBodies()[i];
            if (body)
                physics->resetRigidBodyParam(body);
        }
    } else {
        group->addToWorld();
    }
}

}  // namespace uking::action
