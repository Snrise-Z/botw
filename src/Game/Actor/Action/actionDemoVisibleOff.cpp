#include "Game/Actor/Action/actionDemoVisibleOff.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

DemoVisibleOff::DemoVisibleOff(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoVisibleOff::~DemoVisibleOff() = default;

void DemoVisibleOff::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);

    if (!ksys::evt::Manager::instance()->isActiveEventTimeline()) {
        if (auto* xlink = actor->getXLink()) {
            xlink->sleep(1);
            xlink->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::SyncedWithWearer);
        }
    }

    if (auto* body = actor->getPhysicsMainBody()) {
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }

    getActor()->setFlag(ksys::act::Actor::ActorFlag::IsSheathed, true);

    if (auto* as_list = getActor()->getASList())
        as_list->setBone("Root");
}

void DemoVisibleOff::leave_() {
    auto* actor = mActor;
    actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);

    if (!ksys::evt::Manager::instance()->isActiveEventTimeline()) {
        if (auto* xlink = actor->getXLink()) {
            xlink->toggle(1);
            xlink->mFlags |= u32(ksys::xlink::ActorEffects::Flag::SyncedWithWearer);
        }
    }

    if (auto* physics = getActor()->getPhysics()) {
        physics->disableDrawIfClothSet();
        physics->setClothVisibilitySetting(1);
    }

    if (auto* as_list = getActor()->getASList())
        as_list->resetBone();

    getActor()->setFlag(ksys::act::Actor::ActorFlag::IsSheathed, false);
}

}  // namespace uking::action
