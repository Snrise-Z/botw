#include "Game/Actor/Action/actionDemoTriggerToggleVisible.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

DemoTriggerToggleVisible::DemoTriggerToggleVisible(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DemoTriggerToggleVisible::~DemoTriggerToggleVisible() = default;

bool DemoTriggerToggleVisible::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DemoTriggerToggleVisible::loadParams_() {
    getDynamicParam(&mIsVisible_d, "IsVisible");
    getDynamicParam(&mIsXLinkHandling_d, "IsXLinkHandling");
    getDynamicParam(&mIsClothHandling_d, "IsClothHandling");
}

bool DemoTriggerToggleVisible::oneShot_() {
    auto* actor = getActor();

    if (auto* body = actor->getPhysicsMainBody()) {
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }

    if (*mIsVisible_d) {
        actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
        actor->setFlag(ksys::act::Actor::ActorFlag::IsSheathed, false);

        if (*mIsXLinkHandling_d) {
            if (auto* xlink = actor->getXLink()) {
                xlink->toggle(1);
                xlink->mFlags |= u32(ksys::xlink::ActorEffects::Flag::SyncedWithWearer);
            }
        }

        if (*mIsClothHandling_d) {
            if (auto* physics = actor->getPhysics()) {
                physics->disableDrawIfClothSet();
                physics->setClothVisibilitySetting(1);
            }
        }
    } else {
        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
        actor->setFlag(ksys::act::Actor::ActorFlag::IsSheathed, true);

        if (*mIsXLinkHandling_d) {
            if (auto* xlink = actor->getXLink()) {
                xlink->sleep(1);
                xlink->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::SyncedWithWearer);
            }
        }
    }

    return true;
}

}  // namespace uking::action
