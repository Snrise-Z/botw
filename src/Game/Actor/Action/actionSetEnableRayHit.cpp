#include "Game/Actor/Action/actionSetEnableRayHit.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

SetEnableRayHit::SetEnableRayHit(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetEnableRayHit::~SetEnableRayHit() = default;

bool SetEnableRayHit::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SetEnableRayHit::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* body_group = mActor->getPhysics()->findBodyGroupByName(uking::act::getStr_Tgt().cstr());
    if (body_group) {
        if (auto* body = body_group->getRigidBody(0))
            body->setExcludeFromRayCasts();
    }

    mFlags.set(ActionBase::Flag::Changeable);
}

void SetEnableRayHit::leave_() {
    ksys::act::ai::Action::leave_();
}

void SetEnableRayHit::loadParams_() {}

void SetEnableRayHit::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
