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

private:
    /// CombatActor's own members are not modelled yet; only the size of the class is needed so
    /// that the members of derived classes end up at the right offsets.
    /* 0xb90 */ u8 _b90[0xa0];
};
KSYS_CHECK_SIZE_NX150(CombatActor, 0xc30);

}  // namespace uking::act
