#pragma once

#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

class SwarmUnitBase;

/// A swarm: an enemy whose sub-models are animated as separate units that move around the actor.
/// Only the members used by the AI classes have been modelled so far.
class Swarm : public Enemy {
    SEAD_RTTI_OVERRIDE(Swarm, Enemy)
public:
    /// Hook called by AddSwarmMove::enter_ with the AI's material animation @a name; it has no
    /// effect in release builds. The name is inferred from that call site and its argument.
    void setMaterialAnim(const sead::SafeString& name);

    /// The swarm units; each unit drives one of the actor's sub-models.
    /* 0x14c8 */ sead::Buffer<SwarmUnitBase*> mUnits;

private:
    u8 _14d8[0x1640 - 0x14d8];
};
KSYS_CHECK_SIZE_NX150(Swarm, 0x1640);

/// Moves the swarm units of @a actor around it, using the swarm's default unit pattern.
/// @param out_move_vec       Receives the move vector the swarm units follow.
/// @param cur_move_vec       The move vector the swarm units are currently following.
/// @param out_num_collisions Receives how many of the swarm's collision slots are blocking it.
/// @param skip_apply         When set, the new unit transforms are not written back to the units.
/// @param speed              The speed at which the units move.
/// @returns whether the swarm still has a valid move.
bool updateSwarmMembersMoveDefaultMaybe(ksys::act::Actor* actor, sead::Vector3f* out_move_vec,
                                        const sead::Vector3f* cur_move_vec, s32* out_num_collisions,
                                        bool skip_apply, f32 speed);

/// Rotates the models of all of @a actor's swarm units towards the velocity they are moving in,
/// using @a up as the up direction of the rotation.
void rotateSwarmUnitsUpToVelocity(ksys::act::Actor* actor, const sead::Vector3f& up);

/// Plays the material animation @a name at @a frame on all of @a actor's swarm units.
void setAllSwarmUnitsMaterialAnim(ksys::act::Actor* actor, f32 frame, const sead::SafeString& name);

}  // namespace uking::act
