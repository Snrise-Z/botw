#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys::act {

/// Names of the actors that should be reset on a system reset. They are split from the
/// comma-separated list passed to deleteAllActors.
extern sead::SafeArray<sead::FixedSafeString<64>, 8> sResetActorNames;

/// Reset type of the last deleteAllActors call (read by Actor::shouldResetAtSystemReset).
extern s32 sResetActorType;

/// Whether actors should only be reset when they are close to sResetActorPos.
extern bool sUseResetActorPos;

/// Position used for the distance check in Actor::shouldResetAtSystemReset.
extern sead::Vector3f sResetActorPos;

/// Deletes all actors of the current stage.
/// @param reset_type  Reset type; 0 resets the game data and placement state, 1 clears the
///                    StolenBook flags, 2 marks enemy/NPC placement objects as being reset.
/// @param actor_names Comma-separated list of actor names that must always be reset.
/// @param use_reset_pos Whether only actors near @a reset_pos should be reset.
/// @param reset_pos   Position used when @a use_reset_pos is set.
/// @param clear_gear_mgr_targets Whether to clear ActorFlag2::IsGearMgrTarget on the actors.
void deleteAllActors(s32 reset_type, const sead::SafeString& actor_names, bool use_reset_pos,
                     const sead::Vector3f& reset_pos, bool clear_gear_mgr_targets);

/// Returns whether every actor that has to be deleted for a system reset is gone.
bool areAllActorsDeletedForReset();

}  // namespace ksys::act
