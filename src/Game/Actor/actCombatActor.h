#pragma once

#include "Game/Actor/actDynamicActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// Combat actor.
/// TODO: incomplete. Only the static helpers needed so far are declared, and the class's
/// members are not modelled yet.
class CombatActor : public DynamicActor {
    SEAD_RTTI_OVERRIDE(CombatActor, DynamicActor)
public:
    /// Returns whether the actor accessed by @a accessor is a combat actor.
    static bool isCombatActor(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the angle within which the actor accessed by @a accessor can guard attacks.
    static f32 getGuardableAngle(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the actor accessed by @a accessor is guarding.
    static bool isGuard(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the actor accessed by @a accessor just guarded (a parry).
    static bool isGuardJust(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the mirror level of the actor accessed by @a accessor (used by reflected beams).
    static s32 getMirrorLevel(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Resets the link to the weapon actor equipped in the given slot.
    void resetEquippedWeaponLink(s32 slot);
};

}  // namespace uking::act
