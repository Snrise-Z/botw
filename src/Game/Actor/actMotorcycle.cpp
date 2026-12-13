#include "Game/Actor/actMotorcycle.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"

namespace uking::act {

// NON_MATCHING: the compiler keeps the RTTI guard variable address in a callee-saved register and
// reuses it for the repeated checks instead of recomputing it; the checks and calls themselves are
// unchanged. Codegen only.
bool Motorcycle::ContactCallback::invoke(
    ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
    const ksys::phys::ContactPointInfo::Event& event) {
    // If the motorcycle touches an actor that has the "rolling body" tag, ignore the contact.
    if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(event.body->getUserTag())) {
        ksys::act::ActorLinkConstDataAccess accessor;
        tag->acquireActor(&accessor);
        if (accessor.hasTag(0x8548144d)) {
            *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
            return false;
        }
    }

    // The player's rolling body can also be ignored.
    if (event.body->getContactLayer() == ksys::phys::ContactLayer::EntityRagdoll) {
        if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(event.body->getUserTag())) {
            ksys::act::ActorLinkConstDataAccess accessor;
            tag->acquireActor(&accessor);
            if (!accessor.isPlayerProfile()) {
                *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
                return false;
            }

            if (accessor.isPlayerProfile() && event.body->getHkBodyName() == "RollingBody") {
                *should_disable = ksys::phys::ContactPointInfo::ShouldDisableContact::Yes;
                return false;
            }
        }
    }

    return true;
}

}  // namespace uking::act
