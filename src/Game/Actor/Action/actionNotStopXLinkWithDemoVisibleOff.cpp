#include "Game/Actor/Action/actionNotStopXLinkWithDemoVisibleOff.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

NotStopXLinkWithDemoVisibleOff::NotStopXLinkWithDemoVisibleOff(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

NotStopXLinkWithDemoVisibleOff::~NotStopXLinkWithDemoVisibleOff() = default;

// NON_MATCHING: the compiler reloads the actor pointer for the physics call instead of reusing the
// pointer it already loaded; the calls, conditions and values are identical.
void NotStopXLinkWithDemoVisibleOff::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);

    if (auto* body = mActor->getPhysicsMainBody()) {
        body->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
        body->setAngularVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
    }

    mActor->setFlag(ksys::act::Actor::ActorFlag::IsSheathed, true);

    if (auto* as_list = mActor->getASList())
        as_list->setBone("Root");
}

void NotStopXLinkWithDemoVisibleOff::leave_() {
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);

    if (auto* as_list = mActor->getASList())
        as_list->resetBone();

    mActor->setFlag(ksys::act::Actor::ActorFlag::IsSheathed, false);
}

}  // namespace uking::action
