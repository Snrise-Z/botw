#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources that refer to a weapon @a mActor can pick up, or to an actor it can
/// grab. A target that is not grabbed through the attention client only matches when
/// @a mAcceptAttached is set and the target is attached to another actor.
class IsPickableWeaponOrGrabbableActorFilter : public ksys::act::AwarenessFilter {
public:
    IsPickableWeaponOrGrabbableActorFilter(ksys::act::Actor* actor, bool can_grab_heavy,
                                           bool accept_attached)
        : mActor(actor), mCanGrabHeavy(can_grab_heavy), mAcceptAttached(accept_attached) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;

private:
    /* 0x28 */ ksys::act::Actor* mActor;
    /// Passed to the grab attention check: whether @a mActor may grab heavy actors.
    /* 0x30 */ bool mCanGrabHeavy;
    /// Whether an attached target that does not use the grab attention client is accepted.
    /* 0x31 */ bool mAcceptAttached;
};
KSYS_CHECK_SIZE_NX150(IsPickableWeaponOrGrabbableActorFilter, 0x38);

}  // namespace uking::ai
