#pragma once

#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/System/actBodyHit.h"
#include "Game/Actor/actActorPhysicsState.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "Game/Actor/actOnGroundContact.h"
#include "Game/Actor/actRagdollBody.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/System/VFR.h"

namespace sead {
class Heap;
}

namespace gsys {
class Model;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class AwarenessSource;
class BaseProc;
class BaseProcHandle;
class BaseProcLink;
class BoneControlSpine;
class Chemical;
class InstParamPack;
}  // namespace ksys::act

namespace ksys::map {
class Object;
class Rail;
}  // namespace ksys::map

namespace ksys::as {
class ASList;
}  // namespace ksys::as

namespace ksys::chm {
class Object;
}  // namespace ksys::chm

namespace uking::ai {
class MessageSenderPreyDead;

/// Enables or disables every constraint of @a actor's ragdoll.
/// The body (0x71005e1b7c) has not been decompiled yet; only its signature is known.
void setRagdollConstraintsEnabled(ksys::act::Actor* actor, bool enabled);
}  // namespace uking::ai

namespace ksys::phys {
class NavMeshCharacter;
class SystemGroupHandler;
class CharacterController;
class MaterialMask;
class RigidBody;
class RayCast;
enum class ContactLayerType;
}  // namespace ksys::phys

namespace uking::act {

class Enemy;
class Guardian;
/// Held state of a DynamicActor; not modelled yet (only pointers to it are passed around).
class HeldState;
class Rideable;
struct WeaponModifierInfo;

/// Applies @a setter's time rate to the automatic animation frame rate of @a actor's model.
/// The body (0x7100ee9b68) has not been decompiled yet; only its signature is known.
void updateModelAnimationFrameRate(ksys::act::Actor* actor, ksys::VFR::ScopedDeltaSetter* setter);

/// Tests a ride target and writes its position when @a source is non-null (0x7100e804e4).
bool isDifferentRideTargetMaybe(sead::Vector3f* pos, ksys::act::Actor* actor,
                                ksys::act::AwarenessSource* source, s32 sensor_index);

/// @return the actor that is currently riding @a actor, or nullptr if there is none.
/// The body (0x7100e81140) has not been decompiled yet; only its signature is known.
ksys::act::Actor* getRideActor(ksys::act::Actor* actor);

/// @return the actor referenced by @a actor's ride info, or nullptr if there is none.
/// The body (0x710073d318) has not been decompiled yet; only its signature is known.
ksys::act::Actor* getRideInfoActor(ksys::act::Actor* actor);

/// @return the rideable component (e.g. a horse) of the actor referenced by @a actor's ride
/// info, or nullptr if there is none.
/// The body (0x710073d3c8) has not been decompiled yet; only its signature is known.
Rideable* getRideInfoActorHorseOptionsMaybe(ksys::act::Actor* actor);

/// Returns the link to the mount, or the empty link if @a actor has no ride info (0x7100e811f0).
const ksys::act::BaseProcLink& getRideActorLink(ksys::act::Actor* actor);

/// Acquires the actor that is currently riding @a actor into @a accessor.
/// @return whether the actor was acquired.
/// The body (0x7100e81220) has not been decompiled yet; only its signature is known.
bool acquireRideActor(ksys::act::Actor* actor, ksys::act::ActorLinkConstDataAccess* accessor);

/// Tests the burnout transformation setting, tolerating a missing actor or parameters
/// (0x71006e8610).
bool isMetamorBurnout(const ksys::act::Actor* actor);

/// Returns the spine controller, or nullptr if bone control is unavailable (0x71007398c0).
ksys::act::BoneControlSpine* getBoneControlSpine(ksys::act::Actor* actor);

/// Writes the actor's gravity (scaled by its gravity factor) to @a out.
/// The body (0x7100ee5b84) has not been decompiled yet; only its signature is known.
void getActorGravity(sead::Vector3f* out, ksys::act::Actor* actor);

/// Resets the actor's maximum fall speed to the standard value (60).
void setActorMaxFallSpeed60(ksys::act::Actor* actor);

/// @return the main rigid body of @a actor, or nullptr if @a actor has no physics.
/// The body (0x71007394dc) has not been decompiled yet; only its signature is known.
ksys::phys::RigidBody* getPhysicsMainBodyNullSafe(ksys::act::Actor* actor);

/// @return the physics system group handler for @a actor of the given layer type.
/// The body (0x710072e804) has not been decompiled yet; only its signature is known.
ksys::phys::SystemGroupHandler*
getActorPhysicsSystemGroupHandler(ksys::act::Actor* actor, ksys::phys::ContactLayerType type);

/// Points @a cc's front direction at @a dir.
/// The body (0x710072c1b4) has not been decompiled yet; only its signature is known.
void setCharacterControllerFrontDir(ksys::phys::CharacterController* cc, const sead::Vector3f& dir);

/// Sets the gravity factor of @a actor's character controller, or of its main rigid body when the
/// actor has no character controller (0x710072dc9c).
void setActorGravityFactor(ksys::act::Actor* actor, f32 gravity_factor);

/// Applies @a impulse to @a actor's character controller if it has one, or to the actor's main
/// rigid body otherwise (0x7100ee5aa8).
void applyImpulseToActor(ksys::act::Actor* actor, const sead::Vector3f& impulse);

/// @return whether @a actor is currently aiming with a rune.
/// The body (0x710084cdd4) has not been decompiled yet; only its signature is known.
bool isRuneAiming(const ksys::act::Actor* actor);

/// @return whether @a actor has triggered the use of a rune.
/// The body (0x710084cdec) has not been decompiled yet; only its signature is known.
bool isRuneUseTriggered(const ksys::act::Actor* actor);

/// Returns whether @a actor's life is at or below @a rate of its maximum life.
/// The body (0x710073d51c) has not been decompiled yet; only its signature is known.
bool checkHpRate(ksys::act::Actor* actor, f32 rate);

/// @return whether the player is currently dead.
/// The body (0x710072b660) has not been decompiled yet; only its signature is known.
bool isPlayerDead();

/// Returns whether the player is currently playing a damage or death action.
/// The body (0x710072b6c8) has not been decompiled yet; only its signature is known.
bool isPlayerDamageOrDeathActionActiveMaybe();

/// Always returns true. The body (0x71008529e8) has not been decompiled yet; only its signature
/// is known.
bool return1_0();

/// Enables the ground-object and tree physics layers on @a raycast and sets its ground hit type.
/// The body (0x71007a5230) has not been decompiled yet; only its signature is known.
void enableRayCastGroundObjectAndTreeLayers(ksys::phys::RayCast& raycast);

/// Enables the ray cast layers used to detect ground objects and characters.
/// The body (0x71007a52a4) has not been decompiled yet; only its signature is known.
void enableRayCastGroundObjectAndCharacterLayers(ksys::phys::RayCast& raycast);

/// Adds the actor's "Tgt" rigid bodies to the physics world.
void addTgtRigidBodiesToWorld(ksys::act::Actor* actor);

/// Removes the actor's "Tgt" rigid bodies from the physics world.
void removeTgtRigidBodiesFromWorld(ksys::act::Actor* actor);

/// Returns how many of the boss's remains have already been cleared (0 for the final boss).
s32 getNumberOfClearedRemains();

/// Returns how many of the Divine Beasts (wind, water, fire and electric) have been freed.
/// The body (0x71002d02ac) has not been decompiled yet; only its signature is known.
s32 getNumberOfDeadBlights();

/// @return whether the actor is currently touching ground.
bool isBgGroundHit(ksys::act::Actor* actor, bool ignore);

/// Makes @a actor vanish, as the clones of the Priest Boss do when they are dispelled.
/// The body (0x710071eba4) has not been decompiled yet; only its signature is known.
void vanishEnemy(ksys::act::Actor* actor);

/// @return whether @a actor has a contact collector.
/// The body (0x71007a40a8) has not been decompiled yet; only its signature is known.
bool actorHasContactCollector(ksys::act::Actor* actor);

/// @return whether @a actor is currently in contact with a steep surface.
/// The body (0x71007a4638) has not been decompiled yet; only its signature is known.
bool hasSteepContact(ksys::act::Actor* actor, bool ignore);

/// @return whether @a actor has a sensor attack of one of a fixed set of attack types.
/// The body (0x71007a274c) has not been decompiled yet; only its signature is known.
bool hasSensorAttackOfType(ksys::act::Actor* actor);

/// Resumes the actor's bone control (0x7100739918).
void resumeBoneControl(ksys::act::Actor* actor);

/// @return whether @a actor has the type of the enemy the target of @a link escaped from.
/// The body (0x7100739930) has not been decompiled yet; only its signature is known.
bool isInEnemyRaceEscapeAttackedActorType(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);

/// Whether @a actor can use the EnemyTarget tag to target the actor referenced by @a accessor.
bool isEnemyRaceTargetByTag(ksys::act::Actor* actor,
                            const ksys::act::ActorLinkConstDataAccess& accessor);

/// Tests the profile against the EnemyRace TargetActorType list.
bool isInEnemyRaceTargetActorType(ksys::act::Actor* actor, const sead::SafeString& profile);

/// Whether @a actor belongs to the enemy team of the actor referenced by @a link.
bool isActorInEnemyTeamOfLink(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);

/// @return whether @a actor is in a combat state.
bool isEnemyInCombatStateMaybe(ksys::act::Actor* actor, bool include_alerted);

/// @return the attack power of @a actor.
/// The body (0x710073632c) has not been decompiled yet; only its signature is known.
s32 getEnemyAtkPower(ksys::act::Actor* actor);

/// @return the damage reduction of the actor accessed by @a accessor, in attack power units.
/// The body (0x71006def64) has not been decompiled yet; only its signature is known.
s32 getActorDamageReduction(const ksys::act::ActorLinkConstDataAccess& accessor);

/// @return whether the actor referenced by @a link has the "explosives enemy" tag.
/// The body (0x7100736460) has not been decompiled yet; only its signature is known.
bool isExplosivesEnemyAILink(ksys::act::BaseProcLink* link);

/// @return whether the AI boolean flag @a name of the actor referenced by @a link is set.
/// The body (0x710073697c) has not been decompiled yet; only its signature is known.
bool getLinkActorAIBool(ksys::act::BaseProcLink* link, const sead::SafeString& name);

/// @return whether the boolean actor parameter @a name of the actor referenced by @a link is set.
/// The body (0x71007369d0) has not been decompiled yet; only its signature is known.
bool getLinkActorBoolParam(ksys::act::BaseProcLink* link, const sead::SafeString& name);

/// @return whether the actor referenced by @a link is a warrior NPC.
/// The body (0x7100736414) has not been decompiled yet; only its signature is known.
bool isWarriorNpcLinkMaybe(ksys::act::BaseProcLink* link);

/// @return whether the actor referenced by @a link is a simple Korok.
/// The body (0x71007368a4) has not been decompiled yet; only its signature is known.
bool isKokkoLink(ksys::act::BaseProcLink* link);

/// @return whether the actor acquired by @a accessor is currently touching ground.
bool isBgGroundHitFromAccess(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Reactions the target actor of an enemy's "view" AI can currently be showing.
bool isEnemyShownNoise(const ksys::act::ActorLinkConstDataAccess& accessor);
bool isEnemyShownHappy(const ksys::act::ActorLinkConstDataAccess& accessor);
bool isEnemyShownSit(const ksys::act::ActorLinkConstDataAccess& accessor);

/// @return the Guardian accessed by @a accessor, or null if it is not a Guardian.
Guardian* getGuardianFromAccessorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

/// @return the state of the Guardian accessed by @a accessor.
s32 getGuardianStateFromAccessor(const ksys::act::ActorLinkConstDataAccess& accessor);

/// @return whether the horse accessed by @a accessor should be shown on the map.
bool isHorseMapIconEnabled(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Returns whether a linked horse has any of the specified flags (0x7100081354).
bool isHorseWithFlags(const ksys::act::ActorLinkConstDataAccess& accessor, u16 flags);

/// Returns whether the current location prevents use of the Wolf Link amiibo (0x7100742e30).
bool cannotUseWolfLinkAmiibo();

/// @return the ground contact with the given index of @a actor, or nullptr.
OnGroundContact* getOnGroundContactForActor(ksys::act::Actor* actor, s32 index);

/// @return how many of @a actor's contacts are on the ground.
s32 getNumOnGroundContactsForActor(ksys::act::Actor* actor);

/// @return the steep contact with the given index of @a actor, or nullptr.
OnGroundContact* getSteepContact(ksys::act::Actor* actor, s32 index);

/// @return how many of @a actor's contacts are on a steep surface.
s32 getNumSteepContactsForActor(ksys::act::Actor* actor);

/// @return whether @a actor's chemical is active for the chemical type @a type; -1 selects the
/// actor's own type.
bool isActorChemicalStateActiveForOwnTypeMaybe(ksys::act::Actor* actor, s32 type);

/// Sets @a actor's forced drop position to @a src_pos; @a pos receives a copy of it.
/// @return whether the drop position was applied.
bool setActorForceDropPos(ksys::act::Actor* actor, sead::Vector3f* pos, sead::Vector3f* src_pos);

/// @return whether @a actor's model has a bone with the given name.
bool hasModelBone(ksys::act::Actor* actor, const sead::SafeString& name);

/// @return whether @a name is the actor name of one of the equipment stand actors.
bool isActorNameInEquipStandSlots(const sead::SafeString& name);

/// @return whether the equipment stand slot @a slot already holds an actor.
/// The body (0x7100700a78) has not been decompiled yet; only its signature is known.
bool isEquipStandSlotOccupied(s32 slot);

/// Clears the in-use flags of the equipment stand slot @a slot so that another actor can be
/// displayed there.
/// The body (0x7100700f1c) has not been decompiled yet; only its signature is known.
void clearEquipStandSlotFlags(s32 slot);

/// @return whether @a proc is a weapon that can be displayed on the equipment stand in slot
/// @a slot.
/// The body (0x7100701774) has not been decompiled yet; only its signature is known.
bool isWeaponEquipStandReadyMaybe(ksys::act::BaseProc* proc, s32 slot);

/// Removes the equipped weapon with the given @a name from the player's pouch. Still
/// undecompiled.
void removeFromInventoryIfEquipped(const sead::SafeString& name);

/// @return whether the actor has any body hits.
bool hasBodyHitsForActor(ksys::act::Actor* actor, bool ignore);

/// @return whether the actor's nav agent is standing on a traversable face.
bool isNavAgentOnTraversableFace(ksys::act::Actor* actor);

/// @return whether the actor has a body hit from the actor referenced by @a link.
bool hasBodyHitFromLink(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);

/// @return whether the actor has a body hit from @a other.
bool hasBodyHitFromActor(ksys::act::Actor* actor, ksys::act::Actor* other);

/// @return how many body hits the actor has.
s32 getNumBodyHitsForActor(ksys::act::Actor* actor);

/// @return the actor's body hit with the given index, or nullptr.
BodyHit* getBodyHit(ksys::act::Actor* actor, s32 index);

/// Checks whether the nav mesh in front of @a actor is clear. @a out_pos is written when it is not
/// null; @a dist is the ray length, with a negative value selecting the default length.
bool isNavMeshFrontClear(sead::Vector3f* out_pos, f32 dist, ksys::act::Actor* actor);

/// Checks whether there is a clear line of sight from @a pos on the nav mesh of @a nav_mesh.
/// The hit position is written to @a hit_pos when it is not null.
bool checkNavMeshLineOfSightFromPos(sead::Vector3f* hit_pos, ksys::phys::NavMeshCharacter* nav_mesh,
                                    const sead::Vector3f& pos, f32 length, f32 angle);

/// Checks whether there is a clear line of sight from @a pos on the nav mesh of @a nav_mesh.
/// The hit position is written to @a hit_pos when it is not null.
bool checkNavMeshLineOfSightForCharacterMaybe(sead::Vector3f* hit_pos,
                                              ksys::phys::NavMeshCharacter* nav_mesh,
                                              const sead::Vector3f& pos, f32 length);

/// Checks whether there is a clear line of sight from @a from to @a to on @a actor's nav mesh.
/// @a out_pos is written when it is not null.
bool checkNavMeshLineOfSightFromPosToTargetSimple(ksys::act::Actor* actor,
                                                  const sead::Vector3f& from,
                                                  const sead::Vector3f& to,
                                                  sead::Vector3f* out_pos);

/// Checks whether there is a clear line of sight from @a from to @a to on @a actor's nav mesh,
/// within the given @a length and @a angle limits (negative values select the defaults). The hit
/// position is written to @a hit_pos when it is not null.
/// The body (0x710072f99c) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightFromPosToPos(f32 length, f32 angle, ksys::act::Actor* actor,
                                         const sead::Vector3f& from, const sead::Vector3f& to,
                                         sead::Vector3f* hit_pos, s32 flag);

/// Like checkNavMeshLineOfSightFromPosToPos, but the nav mesh character's agent radius, scaled by
/// @a margin, is added to the query. The body (0x710072fbd4) has not been decompiled yet; only its
/// signature is known.
bool checkNavMeshLineOfSightFromPosToPosWithAgentMargin(f32 margin, f32 length,
                                                        ksys::act::Actor* actor,
                                                        const sead::Vector3f& from,
                                                        const sead::Vector3f& to,
                                                        sead::Vector3f* hit_pos, s32 flag);

/// Checks whether there is a clear line of sight from @a pos along @a dir on @a actor's nav mesh
/// within the given @a length and @a angle limits (negative values select the defaults). The hit
/// position is written to @a hit_pos when it is not null.
/// The body (0x710072fd0c) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightFromPosAlongDir2Maybe(f32 length, f32 angle, f32 angle2, f32 angle3,
                                                  ksys::act::Actor* actor,
                                                  const sead::Vector3f& pos,
                                                  const sead::Vector3f& dir,
                                                  sead::Vector3f* hit_pos, s32 flag);

/// Returns the scaled agent radius, or zero if the actor has no nav mesh character.
f32 getNavMeshAgentRadius(ksys::act::Actor* actor);

/// Starts the line check @a start_offset units along @a dir, using the actor's agent radius
/// for negative offsets. The third float and the flag are unused in this variant.
bool checkNavMeshLineOfSightAlongDirBeyondAgentRadiusMaybe(
    f32 length, f32 tolerance, f32, f32 start_offset, ksys::act::Actor* actor,
    const sead::Vector3f& pos, const sead::Vector3f& dir, sead::Vector3f* hit_pos, s32 flag);

/// Checks whether @a actor can reach @a to from @a from on its nav mesh within its agent radius.
/// @a out_pos is written when it is not null.
/// The body (0x710072f7d0) has not been decompiled yet; only its signature is known.
bool navMeshCanReachTargetWithinAgentRadiusMaybe(ksys::act::Actor* actor,
                                                 const sead::Vector3f& from,
                                                 const sead::Vector3f& to, sead::Vector3f* out_pos,
                                                 s32 flag);

/// Checks whether @a actor can reach @a to from @a from on its nav mesh within its agent radius
/// plus @a reach (e.g. the reach of a weapon). @a out_pos is written when it is not null.
/// The body (0x710072f854) has not been decompiled yet; only its signature is known.
bool navMeshCanReachTargetWithinAgentRadiusPlusMaybe(ksys::act::Actor* actor,
                                                     const sead::Vector3f& from,
                                                     const sead::Vector3f& to, f32 reach,
                                                     sead::Vector3f* out_pos, s32 flag);

/// Checks whether there is a clear line of sight from @a actor to its target position.
/// The hit position is written to @a hit_pos when it is not null.
/// The body (0x710072e154) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightToTargetSimpleMaybe(ksys::act::Actor* actor,
                                                const sead::Vector3f* target_pos,
                                                sead::Vector3f* hit_pos, s32 flag);

/// Returns true for non-Stal actors and for Stal actors with a left arm (0x7100726f20).
bool isStalLeftArmActorPresent(ksys::act::Actor* actor);

/// Tests the distance between the actors' current positions (0x71007302cc).
bool isActorWithinDistOfActor(ksys::act::Actor* actor, ksys::act::Actor* other, f32 dist);

/// Checks whether @a actor is within @a dist of the actor referenced by @a link.
/// The body (0x710073033c) has not been decompiled yet; only its signature is known.
bool isActorWithinDistOfLink(ksys::act::Actor* actor, ksys::act::BaseProcLink* link, f32 dist);

/// Checks the path from @a from to @a to against @a pos and the enemy's threats (0x710001a204).
bool isSegmentAwayFromPosAndEnemyThreats(Enemy* enemy, const sead::Vector3f& to,
                                         const sead::Vector3f& from, const sead::Vector3f& pos,
                                         f32 dist);

/// Checks whether the segment from @a from to @a to is far enough (at least @a dist) away from
/// the enemy threats of @a actor.
/// The body (0x710001a2b0) has not been decompiled yet; only its signature is known.
bool isSegmentAwayFromEnemyThreats(ksys::act::Actor* actor, const sead::Vector3f* from,
                                   const sead::Vector3f* to, f32 dist);

/// Checks whether there is a clear line of sight from @a actor to @a target_pos within @a radius.
/// The hit position is written to @a hit_pos when it is not null.
/// The body (0x710072cb78) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightToTarget(ksys::act::Actor* actor, const sead::Vector3f* target_pos,
                                     sead::Vector3f* hit_pos, s32 flag, f32 radius);

/// Checks whether there is a clear line of sight from @a actor to @a target_pos on its nav mesh,
/// using @a radius as the tolerance. The position that was reached is written to @a out_pos when
/// it is not null.
/// The body (0x710072f8e4) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightFromActorToTarget(ksys::act::Actor* actor,
                                              const sead::Vector3f* target_pos,
                                              sead::Vector3f* out_pos, f32 radius);

/// Checks whether there is a clear line of sight from @a actor to @a target_pos on its nav mesh,
/// requiring the position that was reached to be within @a tolerance of the target and allowing
/// a height difference of up to @a height_diff. The position that was reached is written to
/// @a out_pos when it is not null.
/// The body (0x710072f944) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightFromActorToTargetWithRadius(ksys::act::Actor* actor,
                                                        const sead::Vector3f* target_pos,
                                                        sead::Vector3f* out_pos, f32 tolerance,
                                                        f32 height_diff);

/// Checks whether there is a clear line of sight from @a actor to @a pos on the nav mesh.
/// The hit position is written to @a hit_pos when it is not null.
/// The body (0x710072fab0) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightFromActorToPosMaybe(f32 length, f32 angle, ksys::act::Actor* actor,
                                                const sead::Vector3f& pos, sead::Vector3f* hit_pos,
                                                s32 flag);

/// Checks whether there is a clear line of sight from @a actor along @a dir for @a length
/// units. The position that is reached is written to @a hit_pos when it is not null.
/// @a flag is forwarded to the nav mesh query; the remaining parameters are unused.
/// The body (0x710072fd28) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightFromActorAlongDir(ksys::act::Actor* actor, const sead::Vector3f& dir,
                                              sead::Vector3f* hit_pos, s32 flag, f32 length,
                                              f32 angle, f32 distance_min, f32 distance_max);

/// Checks whether there is a clear line of sight on the nav mesh from @a actor along @a dir for
/// @a length units. The position that is reached is written to @a hit_pos when it is not null and
/// @a out_reached is set when it is not null.
/// The body (0x710072fec4) has not been decompiled yet; only its signature is known.
bool checkNavMeshLineOfSightAlongDir(f32 length, ksys::act::Actor* actor, const sead::Vector3f& dir,
                                     sead::Vector3f* hit_pos, s32 flag, bool* out_reached);

/// Picks a random nav mesh move target around @a target_pos. @a radius_limit,
/// @a dir_random_value, @a forward_dist_coeff and @a reject_dist_ratio tune how the target is
/// picked. @a dir_range_rad is the angular spread of the candidate directions.
/// Returns whether a target was found.
/// The body (0x7100e816e4) has not been decompiled yet; only its signature is known.
bool setRandomNavMeshMoveTargets(f32 dir_range_rad, f32 radius_limit, f32 dir_random_value,
                                 f32 forward_dist_coeff, f32 reject_dist_ratio,
                                 ksys::act::Actor* actor, const sead::Vector3f* target_pos);

/// @return whether @a pos lies within the horizontal cone in front of @a mtx with the given
/// half-angle.
bool isPosInMtxFrontConeHorizontal(const sead::Vector3f& pos, const sead::Matrix34f& mtx,
                                   f32 angle);

/// @return whether the horizontal direction from @a from to @a to is within @a angle radians of
/// the horizontal direction @a dir.
/// The body (0x710072dcfc) has not been decompiled yet; only its signature is known.
bool isHorizontalDirWithinAngle(const sead::Vector3f& to, const sead::Vector3f& from,
                                const sead::Vector3f& dir, f32 angle);

/// @return whether @a pos is inside the cone with its origin at @a cone_origin, facing
/// @a cone_dir, and within the given vertical range, and whether there is nothing between the two
/// positions blocking the view.
/// The body (0x710072def0) has not been decompiled yet; only its signature is known.
bool isPosInConeAndUnobstructed(const sead::Vector3f& pos, const sead::Vector3f& cone_origin,
                                const sead::Vector3f& cone_dir, f32 range, f32 min_height,
                                f32 max_height, f32 angle, f32 max_distance, f32 y_offset);

/// @return whether @a actor cannot see its enemy target, i.e. the target is outside the given
/// vertical range or the view is obstructed.
/// The body (0x7100730bb8) has not been decompiled yet; only its signature is known.
bool cannotSeeEnemyTarget(ksys::act::Actor* actor, f32 range, f32 min_height, f32 max_height);

/// @return whether @a pos lies on the nav mesh within @a radius.
/// The body (0x710072e304) has not been decompiled yet; only its signature is known.
bool isPosOnNavMesh(const sead::Vector3f& pos, f32 radius);

/// @return whether the nav mesh line of sight from @a from to @a to is clear within
/// @a tolerance, writing the clearance position to @a out when it is not null. @a height_diff
/// bounds the vertical difference between the two positions.
bool checkNavMeshLineOfSightPosToPosWithTolerance(const sead::Vector3f& from,
                                                  const sead::Vector3f& to, sead::Vector3f* out,
                                                  f32 tolerance, f32 height_diff);

/// @return whether @a actor is a non-Stal Bokoblin, or another actor that has one of the Bokoblin
/// parts.
/// The body (0x7100726f28) has not been decompiled yet; only its signature is known.
bool isNonStalBokoblinOrPart1Present(ksys::act::Actor* actor);

/// Writes the terrain height at @a pos to @a height.
/// @return whether a terrain height could be determined for @a pos (non-zero if it could).
s32 getTerrainHeight(f32* height, const sead::Vector3f& pos);

/// Writes the height of the water surface at @a pos to @a out.
/// @return whether a water height could be determined for @a pos (non-zero if it could).
/// The body (0x710072c494) has not been decompiled yet; only its signature is known.
s32 getWaterHeight(f32* out, const sead::Vector3f& pos);

/// Returns whether the current weather is rain, snow or a thunderstorm.
/// @param include_snow whether snowing should count as bad weather too.
bool callIsRainingOrSnowingOrThunderStorm(bool include_snow);

/// Marks the attacked NPC as saved (i.e. as having granted its reward).
/// The body (0x71007136bc) has not been decompiled yet; only its signature is known.
void setAttackedNpcSavedIfRewarded(ksys::act::Actor* actor);

/// Sets whether the attacked NPC's "saved" flag is set.
/// The body (0x7100713780) has not been decompiled yet; only its signature is known.
void setAttackedNpcSetSavedFlag(ksys::act::Actor* actor, bool flag);

/// Removes the given @a flags from all of the noticed actor links in @a links.
void removeNoticedActorLinkFlagsFromAll(NoticedActorLinks* links, int flags);

/// Returns the index of a random Stal grab part that the actor currently has
/// (1 = left arm, 2 = chin, 3-6 = ribs), or 7 if it has none.
s32 pickRandomStalGrabPart(ksys::act::Actor* actor);

/// @return whether @a actor currently has its Stal head part actor.
/// The body (0x7100726620) has not been decompiled yet; only its signature is known.
bool isStalHeadActorPresent(ksys::act::Actor* actor);

/// @return whether @a actor currently has any of its Stal arm or rib part actors.
/// The body (0x7100728640) has not been decompiled yet; only its signature is known.
bool hasStalArmOrRibParts(ksys::act::Actor* actor);

/// @return whether the accessed NPC has the NPC flag bit 40000 set.
bool isNpcWithFlagBit40000(const ksys::act::ActorLinkConstDataAccess& accessor);

/// @return whether the game is currently in slow motion.
bool isSlowTimeMaybe();

/// @return whether the player's slow-motion (flurry rush) state is currently active.
/// The body (0x710072b7c4) has not been decompiled yet; only its signature is known.
bool isSlowTimeActiveMaybe();

/// The rate at which the game world runs while slow motion is active (a fraction of normal time).
extern const f32 cSlowTimeRate;

/// @return whether the site boss accessed by @a accessor has been damaged.
/// The body (0x71002d3a68) has not been decompiled yet; only its signature is known.
bool siteBossHasDamage(const ksys::act::ActorLinkConstDataAccess& accessor);

/// @return whether the site boss accessed by @a accessor is currently down, i.e. whether it is
/// lying on the ground waiting to get back up. Read by the bow's child devices to pick between
/// the "Down_Wait" and "Wait_Battle" animations.
/// The body (0x71002d3c14) has not been decompiled yet; only its signature is known.
bool siteBossIsDown(const ksys::act::ActorLinkConstDataAccess& accessor);

/// @return whether @a path matches one of the timeline nodes that @a node expands to.
/// @param has_current_node whether the NPC currently has a schedule node set.
bool actionPathMatchesAnyTimelineNode(const sead::SafeString& path, const sead::SafeString& node,
                                      bool has_current_node);

/// @return whether @a path contains the timeline node @a node.
/// When @a out_is_rain_shelter is not null, it is set to whether the node is a rain shelter.
bool actionPathHasTimelineNode(const sead::SafeString& path, const sead::SafeString& node,
                               bool* out_is_rain_shelter);

/// @return whether @a actor is dead or is on its way out (fading out to be deleted).
/// The body (0x710072b8e8) has not been decompiled yet; only its signature is known.
bool isActorDeadOrDying(ksys::act::Actor* actor);

/// @return whether the actors tracked by @a link_a and @a link_b are within @a dist of each
/// other.
bool isLinkWithinDistOfLink(f32 dist, ksys::act::BaseProcLink* link_a,
                            ksys::act::BaseProcLink* link_b);

/// Damps @a actor's horizontal linear velocity towards @a dir by @a ratio.
void dampHorizontalLinearVelocity(ksys::act::Actor* actor, const sead::Vector3f& dir, f32 ratio);

/// Reduces @a actor's angular velocity by @a ratio.
void reduceAngularVelocityByRatio(ksys::act::Actor* actor, f32 ratio);

/// Damps @a actor's linear velocity by @a ratio.
void dampLinearVelocity(ksys::act::Actor* actor, f32 ratio);

/// Makes the target (Tg) rigid body of @a actor with the name @a name query-only.
void setTgtRigidBodyQueryOnlyByName(ksys::act::Actor* actor, const sead::SafeString& name);

/// Restores the target (Tg) rigid body of @a actor that was changed by
/// setTgtRigidBodyQueryOnlyByName.
void resetTgtBodyFromParamByName(ksys::act::Actor* actor, const sead::SafeString& name);

/// Sets whether the actor's targeting (Tg) should ignore obstacles.
void setTgIgnoreObstacle(ksys::act::Actor* actor, bool ignore);

/// Sets whether the actor's AT (attack) collision should ignore obstacles.
void setAtIgnoreObstacle(ksys::act::Actor* actor, bool ignore);

/// Disables all of @a actor's attention clients and makes its target body contact layer
/// query-only.
/// The body (0x710072bb28) has not been decompiled yet; only its signature is known.
void disableAttClientsAndTgtBodyContact(ksys::act::Actor* actor);

/// Enables or disables the contact of @a body's ragdoll bone depending on whether the shape with
/// the body's material is currently visible on the actor's model.
/// The body (0x71007282f8) has not been decompiled yet; only its signature is known.
void setRagdollBoneContactByShapeVisibility(ksys::act::Actor* actor, const RagdollBody& body);

/// Returns whether @a actor's ragdoll has been added to the physics world.
/// The body (0x71011cea90) has not been decompiled yet; only its signature is known.
bool isRagdollAddedToWorld(ksys::act::Actor* actor);

/// Restores @a actor's target body contact layer.
/// The body (0x71007a3800) has not been decompiled yet; only its signature is known.
void restoreTgtBodyContactLayer(ksys::act::Actor* actor);

/// Makes @a actor's target body contact layer query-only.
/// The body (0x71007a397c) has not been decompiled yet; only its signature is known.
void setTgtBodyContactLayerSensorQueryOnly(ksys::act::Actor* actor);

/// Clears the stasis flags 0x10 and 0x4 of @a actor and sets the matching second flag word bit
/// 0x10000.
/// The body (0x710073de08) has not been decompiled yet; only its signature is known.
void clearActorStasisFlags10And4(ksys::act::Actor* actor);

/// Disables @a actor's physics and targeting, saving the state that was changed into @a state.
/// The body (0x710072bb70) has not been decompiled yet; only its signature is known.
void disableActorPhysicsAndTargeting(ksys::act::Actor* actor, ActorPhysicsState* state,
                                     bool keep_life_gage, bool disable_effects);

/// Restores the state saved by disableActorPhysicsAndTargeting.
/// The body (0x710072bec4) has not been decompiled yet; only its signature is known.
void restoreActorPhysicsAndTargeting(ksys::act::Actor* actor, ActorPhysicsState* state,
                                     bool keep_life_gage);

/// Returns the linked actor's previous position, or zero if unavailable (0x7100736a24).
sead::Vector3f getLinkAttentionPos(ksys::act::BaseProcLink* link);

/// @return the scale of the actor acquired by @a accessor, or `sead::Vector3f::ones` if the
/// accessor does not hold an actor.
sead::Vector3f& getActorScale(ksys::act::ActorLinkConstDataAccess* accessor);

struct TargetInfo;

/// Stores @a link (and optionally the matrix/position) as @a target's current target info.
void setTargetInfoMaybe(TargetInfo* target, ksys::act::BaseProcLink* link,
                        const sead::Matrix34f* mtx, const sead::Vector3f* position);

/// @return whether @a actor and the actor linked by @a link are of the same wolf/bear type.
bool isSameAnimalTypeWolfOrBear(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);

/// Checks for a non-domestic rideable inside a non-auto-placement area (0x71006f1df0).
bool isNonDomesticNonAutoPlacementAnimalMaybe(ksys::act::Actor* actor, const sead::Vector3f& pos);

/// Sends the prey-dead message to all prey in range of @a actor.
void sendMessageToAwarePrey(ksys::act::Actor* actor, f32 radius,
                            uking::ai::MessageSenderPreyDead* sender, const sead::Vector3f* pos,
                            s32 type);

/// Damps the linear velocity of @a cc by @a ratio.
void dampCharacterControllerLinearVelocity(ksys::phys::CharacterController* cc, f32 ratio);

/// Damps upward velocity while the character is in the air.
void dampCharacterUpwardVelocity(ksys::phys::CharacterController* cc, f32 ratio);

/// Rotates @a vec towards @a target, limited by @a rate and @a angular_speed_max and by at most
/// @a max_angle; returns whether @a vec was changed.
/// The body (0x71011ee70c) has not been decompiled yet; only its signature is known.
bool chaseVec(sead::Vector3f* vec, const sead::Vector3f& target, f32 rate, f32 angular_speed_max,
              f32 max_angle);

/// Sets @a body's linear velocity to @a velocity, which is a distance per frame.
/// The body (0x7100ee6268) has not been decompiled yet; only its signature is known.
void setRigidBodyFrameVelocity(ksys::phys::RigidBody* body, const sead::Vector3f& velocity);

/// Converts a per-frame angular velocity to the rigid body's per-second units (0x710073771c).
void setRigidBodyFrameAngularVelocity(ksys::phys::RigidBody* body, const sead::Vector3f& velocity);

/// Applies the motion that the animations of @a as_list drive with to @a cc.
/// @param scale scales the anim-driven motion before it is applied.
/// The body (0x7100e7f6fc) has not been decompiled yet; only its signature is known.
void applyAnimDrivenMotionToCharacterController(ksys::as::ASList* as_list,
                                                ksys::phys::CharacterController* cc, f32 scale);

/// Applies the motion that the animations of @a as_list drive with to @a cc.
/// @param scale scales the anim-driven motion before it is applied.
/// The body (0x7100e7f318) has not been decompiled yet; only its signature is known.
void applyAnimDrivenMotionToCharacterControllerScaled(ksys::as::ASList* as_list,
                                                      ksys::phys::CharacterController* cc,
                                                      f32 scale);

/// Sets the movement speed of @a cc to @a speed (a distance per frame) and requests the
/// direction @a dir as the velocity the controller should reach.
/// The body (0x710073770c) has not been decompiled yet; only its signature is known.
void setCharacterControllerMoveSpeedAndVelocity(ksys::phys::CharacterController* cc,
                                                const sead::Vector3f& dir, f32 speed);

/// Sets the movement speed of @a cc to @a speed (a distance per frame); the controller's speed
/// setter takes a speed per second, so the value is multiplied by 30.
/// The body (0x7100737708) has not been decompiled yet; only its signature is known.
void setCharacterControllerMoveSpeedPerFrame(ksys::phys::CharacterController* cc, f32 speed);

/// Sets the movement velocity @a cc should reach during this frame.
void setCharacterControllerFrameVelocity(ksys::phys::CharacterController* cc,
                                         const sead::Vector3f& velocity);

/// Converts a per-frame angular velocity to the controller's per-second units (0x7100737714).
void setCharacterControllerFrameAngularVelocity(ksys::phys::CharacterController* cc,
                                                const sead::Vector3f& velocity);

/// Character-controller state helpers taking the owner rather than the controller.
void ensureActorFreeMovingState(ksys::act::Actor* actor);  // 0x71006f5584
void ensureActorInAirState(ksys::act::Actor* actor);       // 0x71006f55d8
bool isActorInFreeMovingState(ksys::act::Actor* actor);    // 0x71006f566c

/// Switches @a cc to the "in air" character state.
/// The body (0x71006f5538) has not been decompiled yet; only its signature is known.
void ensureInAirState(ksys::phys::CharacterController* cc);

/// Switches @a cc to the "free moving" character state.
/// The body (0x71006f54ec) has not been decompiled yet; only its signature is known.
void ensureFreeMovingState(ksys::phys::CharacterController* cc);

/// Computes the jump speed and jump time needed to reach @a height from @a pos towards
/// @a target_pos under @a gravity. Returns whether the calculation succeeded.
/// The body (0x710072cd88) has not been decompiled yet; only its signature is known.
bool calcJumpSpeedAndTimeForHeight(f32 height, f32* jump_speed, f32* jump_time,
                                   const sead::Vector3f* pos, const sead::Vector3f* target_pos,
                                   const sead::Vector3f* gravity);

/// @return the jump speed needed to reach @a height under @a gravity.
/// The body (0x710072d068) has not been decompiled yet; only its signature is known.
f32 calcJumpSpeedForHeightMaybe(f32 height, const sead::Vector3f* gravity);

/// Computes the number of frames a jump from @a pos towards @a target_pos takes under @a gravity,
/// given the initial vertical speed @a vertical_speed, and writes the horizontal speed needed to
/// reach the target to @a horizontal_speed. Returns whether the target height is reached.
/// The body (0x710072cf4c) has not been decompiled yet; only its signature is known.
bool calcJumpFrameCountAndHorizontalSpeed(f32* horizontal_speed, f32* frame_count,
                                          const sead::Vector3f* pos,
                                          const sead::Vector3f* target_pos,
                                          const sead::Vector3f* gravity, f32 vertical_speed);

/// Returns the link to @a actor's parts actor registered under the name @a name, or the dummy
/// link if @a actor has no parts actor with that name.
/// The body (0x710073e9a8) has not been decompiled yet; only its signature is known.
ksys::act::BaseProcLink& getEnemyPartsActorLink(ksys::act::Actor* actor,
                                                const sead::SafeString& name);

/// Returns whether the accessed actor's LOD state has its flag bit 7 set.
/// The body (0x7100d13f38) has not been decompiled yet; only its signature is known.
bool isActorLodFar(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Returns the state used to decide whether the accessed enemy is a battle target, or -1 if the
/// accessor does not hold one.
/// The body (0x71006e3ec0) has not been decompiled yet; only its signature is known.
s32 getEnemyStateForTargetMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Checks whether the nav mesh face at the given position can be traversed within @a dist.
/// Writes the face position to @a out when it is not null.
/// The body (0x7100742278) has not been decompiled yet; only its signature is known.
bool isNavMeshFaceTraversableAtPos(f32 dist, s32 flag, ksys::phys::NavMeshCharacter* nav_mesh,
                                   sead::Vector3f* out);

/// Rotates @a dir_a towards @a dir_b in @a num_dirs steps and writes the furthest point found
/// along the line of sight of @a nav_mesh in those directions to @a out. When the two directions
/// coincide the whole circle around @a dir_a is swept instead. @a distance and @a tolerance are
/// forwarded to the nav mesh queries.
/// The body (0x71007428ec) has not been decompiled yet; only its signature is known.
void findLineOfSightPointAmongRotatedDirs(sead::Vector3f* out,
                                          ksys::phys::NavMeshCharacter* nav_mesh,
                                          const sead::Vector3f& dir_a, const sead::Vector3f& dir_b,
                                          s32 num_dirs, f32 distance, f32 tolerance);

/// Like findLineOfSightPointAmongRotatedDirs, but takes a single direction, so the whole circle
/// around @a dir is swept.
/// The body (0x71007428dc) has not been decompiled yet; only its signature is known.
void findLineOfSightPointAmongRotatedDirsDefault(sead::Vector3f* out,
                                                 ksys::phys::NavMeshCharacter* nav_mesh,
                                                 const sead::Vector3f& dir, s32 num_dirs,
                                                 f32 distance, f32 tolerance);

/// Writes the point on the ellipsoid around @a mtx that faces @a target towards @a out.
/// The body (0x7100742c7c) has not been decompiled yet; only its signature is known.
void calcEllipsoidPointTowardsPos(sead::Vector3f* out, const sead::Matrix34f& mtx,
                                  const sead::BoundBox3f& aabb, const sead::Vector3f& b);

/// Returns whether there is nav mesh ground below @a pos within @a radius.
/// The body (0x7100742334) has not been decompiled yet; only its signature is known.
bool hasNavMeshGroundBelowPos(const sead::Vector3f& pos, f32 radius);

/// Damps the angular velocity of @a cc by @a ratio.
void dampCharacterControllerAngularVelocity(ksys::phys::CharacterController* cc, f32 ratio);

/// Damps the linear velocity of @a cc by @a ratio, except along @a dir.
void dampCharacterControllerVelocityExceptAlongDir(ksys::phys::CharacterController* cc,
                                                   const sead::Vector3f& dir, f32 ratio);

/// Rotates @a mtx towards @a to from @a from at @a speed. @a flag is forwarded to the axis
/// calculation.
/// @return whether @a mtx was rotated.
/// The body (0x71007407f0) has not been decompiled yet; only its signature is known.
bool rotateMtx33TowardsDirAtSpeed(sead::Matrix33f* mtx, const sead::Vector3f& from,
                                  const sead::Vector3f& to, bool flag, f32 speed);

/// Rotates toward an orientation built from @a dir and @a up, at most @a speed per step.
bool rotateMtx33TowardsDirAtSpeed2(sead::Matrix33f* mtx, const sead::Vector3f& dir,
                                   const sead::Vector3f& up, bool use_front, f32 speed);

/// Rotates @a mtx towards @a dir over time, using the axis derived from @a dir and @a turn_dir
/// and @a up as the up reference. @a flag is forwarded to the rotation and @a turn_dir_flag
/// selects the order of the axis operands.
/// @return whether @a mtx was rotated.
/// The body (0x7100740d50) has not been decompiled yet; only its signature is known.
bool rotateMtx33TowardsDirOverTimeWithTurnDir(sead::Matrix33f* mtx, const sead::Vector3f& dir,
                                              const sead::Vector3f& turn_dir,
                                              const sead::Vector3f& up, bool flag,
                                              bool turn_dir_flag, f32 speed);

/// Chases @a dir with the Y axis of @a mtx, adjusting the rate and step limits for VFR.
bool chaseMtx33YAxisVFR(sead::Matrix33f* mtx, const sead::Vector3f& dir, f32 rate, f32 max_speed,
                        f32 min_speed);

/// Rotates @a mtx's Y axis towards @a dir, easing the rotation by @a rotate_rate and limiting
/// each step to between @a min_speed and @a max_speed radians.
/// @return whether @a mtx was rotated.
/// The body (0x7100740200) has not been decompiled yet; only its signature is known.
bool rotateMtx33YAxisTowardsDirEased(sead::Matrix33f* mtx, const sead::Vector3f& dir,
                                     f32 rotate_rate, f32 max_speed, f32 min_speed);

/// @return whether @a cc's character state is zero; false if @a cc is null.
bool isCharacterState0(ksys::phys::CharacterController* cc);

/// Sets the maximum linear velocity of each present golem leg body (0x7100708ff0).
void setGolemLegsMaxLinearVelocity(ksys::act::Actor* actor, f32 max_velocity);

/// Damps the linear velocity of @a body by @a ratio.
void dampRigidBodyLinearVelocity(ksys::phys::RigidBody* body, f32 ratio);

/// Damps the angular velocity of @a body by @a ratio.
void dampRigidBodyAngularVelocity(ksys::phys::RigidBody* body, f32 ratio);

/// Returns the "Atk" physics body group name.
/// The body (0x71007a24bc) has not been decompiled yet; only its signature is known.
const sead::SafeString& getStr_Atk();

/// Returns the "Tgt" physics body group name.
/// The body (0x71007a24d0) has not been decompiled yet; only its signature is known.
const sead::SafeString& getStr_Tgt();

/// Returns the "Body" physics body group name.
/// The body (0x71007a24e4) has not been decompiled yet; only its signature is known.
const sead::SafeString& getStr_Body();

/// Returns the "EntitySensor" physics body group name.
/// The body (0x71007a250c) has not been decompiled yet; only its signature is known.
const sead::SafeString& getStr_EntitySensor();

/// Returns the "GeneralSensor" physics body group name.
/// The body (0x71007a2548) has not been decompiled yet; only its signature is known.
const sead::SafeString& getStr_GeneralSensor();

/// Returns the "Lod" physics body group name.
/// The body (0x71007a2534) has not been decompiled yet; only its signature is known.
const sead::SafeString& getStr_Lod();

/// Converts the attack direction type name @a name to the corresponding bullet attack direction
/// type, or -1 if @a name is null or empty.
/// The body (0x71007a3a8c) has not been decompiled yet; only its signature is known.
s32 parseAttackDirType(const sead::SafeString* name);

/// Writes the position of the tip of @a actor's body, in the actor's local space, to @a out.
/// The body (0x71002e5ddc) has not been decompiled yet; only its signature is known.
void getActorBodyTipInLocal(ksys::act::Actor* actor, sead::Vector3f* out);

/// Adds the attack rigid body @a body to the physics world. If @a mtx is non-null, the body is
/// moved to @a mtx first.
/// The body (0x71007a2b64) has not been decompiled yet; only its signature is known.
void addAttackRigidBodyToWorld(ksys::phys::RigidBody* body, const sead::Matrix34f* mtx);

/// Resets the contact layer of the attack rigid body @a body based on @a actor's state.
/// The body (0x71007a2eb0) has not been decompiled yet; only its signature is known.
void resetAttackRigidBodyContactLayer(ksys::phys::RigidBody* body, ksys::act::Actor* actor,
                                      ksys::phys::SystemGroupHandler* handler);

/// Switches the attack rigid body @a body to the "SensorNoHit" contact layer so that it stops
/// hitting anything, attaching @a handler to the body.
/// The body (0x71007a3258) has not been decompiled yet; only its signature is known.
void setBodyContactLayerSensorNoHit(ksys::phys::RigidBody* body,
                                    ksys::phys::SystemGroupHandler* handler);

/// Removes the attack rigid body @a body from the physics world if it is in it.
/// The body (0x71007a2d34) has not been decompiled yet; only its signature is known.
void removeAttackRigidBodyFromWorld(ksys::phys::RigidBody* body);

/// Applies SensorNoHit and @a handler to each body in the actor's Atk group.
void setAtkBodiesNoHit(ksys::act::Actor* actor, ksys::phys::SystemGroupHandler* handler);

/// Removes the actor's Atk bodies that are in the world or being added to it.
void removeAtkRigidBodiesFromWorld(ksys::act::Actor* actor);

/// Adds every attack rigid body of @a actor to the physics world.
/// The body (0x7100729ea8) has not been decompiled yet; only its signature is known.
void addAllAttackRigidBodiesToWorld(ksys::act::Actor* actor);

/// Removes every attack rigid body of @a actor from the physics world.
/// The body (0x7100729f34) has not been decompiled yet; only its signature is known.
void removeAllAttackRigidBodiesFromWorld(ksys::act::Actor* actor);

/// Adds the rigid body named @a name in @a actor's "Atk" group to the physics world, moving it to
/// @a mtx if it is non-null.
/// The body (0x71007a2c30) has not been decompiled yet; only its signature is known.
void addAtkBodyToWorldByName(ksys::act::Actor* actor, const sead::SafeString& name,
                             const sead::Matrix34f* mtx);

/// Removes the rigid body named @a name in @a actor's "Atk" group from the physics world.
/// The body (0x71007a2d7c) has not been decompiled yet; only its signature is known.
void removeAtkBodyFromWorldByName(ksys::act::Actor* actor, const sead::SafeString& name);

/// Reactivates the named body in the actor's attack sensor group.
void activateAtkSensorBodyByName(ksys::act::Actor* actor, const sead::SafeString& name);

/// Enables the attack sensor body named @a name on @a actor and assigns @a handler to it.
/// The body (0x71007a302c) has not been decompiled yet; only its signature is known.
void enableAtkSensorBodyByName(ksys::act::Actor* actor, const sead::SafeString& name,
                               ksys::phys::SystemGroupHandler* handler);

/// Moves the rigid body named @a name in @a actor's "Atk" group to the no-hit contact layer.
/// The body (0x71007a3270) has not been decompiled yet; only its signature is known.
void setAtkBodyNoHitByName(ksys::act::Actor* actor, const sead::SafeString& name,
                           ksys::phys::SystemGroupHandler* handler);

/// Gives the item named @a item_name to the player and puts it in the pouch, applying
/// @a modifier to it if non-null.
/// The body (0x710073aa68) has not been decompiled yet; only its signature is known.
void setItemDataToPouch(const sead::SafeString& item_name, const WeaponModifierInfo* modifier);

/// Returns the comma-separated list of item tags that an actor can be given.
/// The body (0x710073bb1c) has not been decompiled yet; only its signature is known.
const char* getCanGetItemTags();

/// @return the physics system group handler of the actor referenced by @a link for the given
/// layer type, or null if the proc does not hold an actor.
/// The body (0x7100738c18) has not been decompiled yet; only its signature is known.
ksys::phys::SystemGroupHandler*
getSystemGroupHandlerFromProcLink(ksys::act::BaseProcLink* link, ksys::phys::ContactLayerType type);

/// Points @a actor's physics group handler at the handler of the actor referenced by @a link.
/// The body (0x7100738cb0) has not been decompiled yet; only its signature is known.
void setPhysicsGroupHandlerFromProcLink(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);

/// Restores the physics group handler @a actor had before setPhysicsGroupHandlerFromProcLink was
/// called.
/// The body (0x7100738dc8) has not been decompiled yet; only its signature is known.
void restorePhysicsGroupHandler(ksys::act::Actor* actor);

/// Points @a actor's physics group handler at the handler of @a other.
/// The body (0x7100738c88) has not been decompiled yet; only its signature is known.
void setPhysicsGroupHandlerFromActor(ksys::act::Actor* actor, ksys::act::Actor* other);

/// @return whether the camera rune's viewfinder is currently active.
/// The body (0x710084a6b8) has not been decompiled yet; only its signature is known.
bool isCameraRuneViewfinderActiveMaybe(ksys::act::Actor* actor);

/// @return the actor name of the Stal head part.
/// The body (0x71007251d0) has not been decompiled yet; only its signature is known.
const char* getStalHeadPartsActorName();

/// @return the actor name of the Stal left arm part.
/// The body (0x71007251dc) has not been decompiled yet; only its signature is known.
const char* getStalLeftArmPartsActorName();

/// @return the drop table index registered on the parts actor that @a link refers to, or -1 if
/// there is no such parts actor or it has no drop table entry.
/// The body (0x710073cdfc) has not been decompiled yet; only its signature is known.
s32 getPartsActorDropTableIndex(ksys::act::Actor* actor, ksys::act::BaseProcLink& link);

/// Requests the creation of an actor named @a name using @a handle and @a heap, or checks whether
/// the actor in @a handle is ready. If the actor in @a handle failed to be created, it is deleted
/// and its creation is requested again.
/// @return whether the actor in @a handle is ready.
/// The body (0x710073db94) has not been decompiled yet; only its signature is known.
bool requestCreateActorOrCheckReady(const char* name, ksys::act::BaseProcHandle* handle,
                                    ksys::act::InstParamPack* params, sead::Heap* heap);

/// Requests the creation of an actor that a treasure chest drops. If @a modifier is non-null its
/// weapon modifiers are applied to the created weapon.
/// The body (0x710073ceb4) has not been decompiled yet; only its signature is known.
void requestCreateActorForTreasureChestDrop(const char* actor_class, const sead::Matrix34f& matrix,
                                            f32 scale, sead::Heap* heap,
                                            ksys::act::BaseProcHandle* handle, s32 life,
                                            bool is_player_put, const WeaponModifierInfo* modifier,
                                            ksys::map::Object* map_object, s32 task_lane_id,
                                            s32 res_lane_id);

/// Selects the actor name and the weapon to equip for a Yiga assassin.
/// @param name written with the actor name to create.
/// @param weapon written with the weapon to equip (may be empty).
/// @param is_junior whether the Junior assassin variant should be forced.
/// @param npc_name the name of the NPC the assassin replaces, used to pick a name variant.
/// @return whether a weapon was selected.
/// The body (0x710073d7fc) has not been decompiled yet; only its signature is known.
bool selectYigaAssassinNameAndWeapon(sead::SafeString* name, sead::SafeString* weapon,
                                     bool is_junior, const char* npc_name);

/// @return the range within which an attack from the weapon in slot @a weapon_idx counts as a
/// just-avoid for @a actor.
f32 getWeaponJustAvoidAcceptRange(ksys::act::Actor* actor, s32 weapon_idx);

/// Dampens the two-float state at @a state towards @a target.
void dampValueTowardsTarget(f32* state, f32 target);

/// @return whether the One-Hit Obliterator trial is currently in progress.
bool isPlayingOneHitObliteratorQuest();

/// Writes the rotation part of @a actor's transform to @a mtx.
void getActorRotationMatrix(sead::Matrix33f* mtx, ksys::act::Actor* actor);

/// Writes @a mtx into the rotation part of @a actor's transform.
void setActorRotationMatrix(sead::Matrix33f* mtx, ksys::act::Actor* actor);

/// Writes the rotation part of @a actor's transform to @a mtx. Identical to
/// getActorRotationMatrix, which the original duplicates.
void getActorRotationMatrix2(sead::Matrix33f* mtx, ksys::act::Actor* actor);

/// Rotates @a mtx towards @a dir, using @a up as the up direction and easing the rotation by
/// @a random. @a max_angle and @a min_angle bound the resulting rotation.
/// @return whether @a mtx was rotated.
bool rotateMatrixTowardsDir(sead::Matrix33f* mtx, const sead::Vector3f& dir,
                            const sead::Vector3f& up, bool flag, f32 random, f32 max_angle,
                            f32 min_angle);

/// Rotates @a mtx towards @a dir, using @a up as the up direction and easing the rotation by
/// @a random. @a max_angle and @a min_angle bound the resulting rotation. Unlike
/// rotateMatrixTowardsDir, the axis calculation is always given the non-parallel case.
/// @return whether @a mtx was rotated.
bool rotateMatrixTowardsDir2(sead::Matrix33f* mtx, const sead::Vector3f& dir,
                             const sead::Vector3f& up, bool flag, f32 random, f32 max_angle,
                             f32 min_angle);

/// Rotates @a mtx towards the orientation of @a target with bounded angular steps.
bool rotateMtx33TowardsMtx34Eased2(sead::Matrix33f* mtx, const sead::Matrix34f& target, f32 ratio,
                                   f32 max_angle, f32 min_angle);

/// Applies the rotation matrix @a mtx to @a cc.
void setCharacterControllerRotationMatrix(sead::Matrix33f* mtx,
                                          ksys::phys::CharacterController* cc);

/// Applies the rotation matrix @a mtx to @a cc. Identical to setCharacterControllerRotationMatrix,
/// which the original duplicates.
void setCharacterControllerRotationMatrix2(sead::Matrix33f* mtx,
                                           ksys::phys::CharacterController* cc);

/// Applies the rotation matrix @a mtx to @a body.
void setRigidBodyRotationFromMtx33(sead::Matrix33f* mtx, ksys::phys::RigidBody* body);

/// @return whether the player is currently free to act.
/// The body (0x71002d2a80) has not been decompiled yet; only its signature is known.
bool isPlayerFreeToActMaybe();

/// Acquires @a proc into @a link under the link's spin lock.
/// The body (0x710070e1f8) has not been decompiled yet; only its signature is known.
void acquireProcLinkLocked(ksys::act::BaseProcLink* link, ksys::act::BaseProc* proc);

/// Fills @a pos with the rail point nearest to @a actor's placement rail.
/// @return whether the actor is at or past the end of its rail.
/// The body (0x710072c7a0) has not been decompiled yet; only its signature is known.
bool findNearestRailPointMaybe(sead::Vector3f* pos, ksys::act::Actor* actor);

/// @return whether @a actor is within @a distance of its home position.
/// The body (0x710072c9fc) has not been decompiled yet; only its signature is known.
bool canReturnAlongPlacementRail(ksys::act::Actor* actor, f32 distance);

/// @return which divine beast @a map_name is the remains of.
/// The body (0x71002ca850) has not been decompiled yet; only its signature is known.
s32 getMainFieldDungeonType(const sead::SafeString& map_name);

/// @return the BGCamera rail for the divine beast of type @a dungeon_type, or nullptr if no
/// such rail exists.
/// The body (0x71002ca808) has not been decompiled yet; only its signature is known.
ksys::map::Rail* findBGCameraRailForDivineBeast(s32 dungeon_type);

/// Sets whether the obstacle-targeting sensor of @a actor ignores obstacles.
/// The body (0x71007a458c) has not been decompiled yet; only its signature is known.
void setTgIgnoreObstacle(ksys::act::Actor* actor, bool ignore_obstacle);

/// Stores @a pos as the BGCamera position of the divine beast of type @a dungeon_type.
/// The body (0x71002ca6ac) has not been decompiled yet; only its signature is known.
void setBGCameraPosForDivineBeast(s32 dungeon_type, const sead::Vector3f& pos);

/// Places @a actor at the start of @a rail, the BGCamera rail of the divine beast of type
/// @a dungeon_type. @a is_allow_rot_axis_x controls whether the actor may rotate around X while
/// moving on the rail.
/// The body (0x71002ca954) has not been decompiled yet; only its signature is known.
void placeActorAtRemainsBGCameraRailStart(ksys::act::Actor* actor, s32 dungeon_type,
                                          ksys::map::Rail* rail, bool is_allow_rot_axis_x);

/// Writes the arm indices for the right, left and back sides based on the direction the actor's
/// neck is facing, as a permutation of 0, 1 and 2.
/// @return whether the indices could be determined.
/// The body (0x71007091ac) has not been decompiled yet; only its signature is known.
bool calcNeckDirSideIndices(ksys::act::Actor* actor, s32* right_idx, s32* left_idx, s32* back_idx);

/// Updates the render options of @a actor's model (opacity, wind and similar parameters) from
/// the actor's current state.
/// The body (0x71011c5630) has not been decompiled yet; only its signature is known.
void updateModelRenderOptions(ksys::act::Actor* actor, gsys::Model* model);

/// @return the index of the arm on the side that matches @a index, based on the direction the
/// actor's neck is facing; -1 if the side cannot be determined.
/// The body (0x710070914c) has not been decompiled yet; only its signature is known.
s32 getNeckSideIndexMatch(ksys::act::Actor* actor, s32 index);

/// Registers the chemical objects of the actor accessed by @a accessor as pairs of @a type with
/// @a chemical in the world's chemical manager.
/// The body (0x7100d12640) has not been decompiled yet; only its signature is known.
void addChemicalPairs(ksys::act::ActorLinkConstDataAccess& accessor, ksys::act::Chemical* chemical,
                      s32 type);

/// @return whether the item actor named @a name can be put in the pouch.
/// The body (0x710073bb88) has not been decompiled yet; only its signature is known.
bool actorHasTagCanGetPouch(const sead::SafeString& name);

/// Plays the "get another item" demo for @a actor, which gives it the item actor named @a name.
/// The body (0x710073b7b4) has not been decompiled yet; only its signature is known.
void triggerGetAnotherItemDemo(ksys::act::Actor* actor, const sead::SafeString& name,
                               bool can_get_pouch, bool set_no_delete_current_actor,
                               WeaponModifierInfo* modifier);

/// Plays the "get item" demo of the item actor @a actor.
/// @param keep_actor whether the actor is kept after the demo instead of being deleted.
/// @param is_first_get selects the first-get demo flow, which plays the demo sound and handles
/// the special items (heart containers, stamina vessels and small keys) separately.
/// @return whether the demo could be started.
/// The body (0x710073b870) has not been decompiled yet; only its signature is known.
bool triggerGetItemDemo(ksys::act::Actor* actor, bool keep_actor, bool is_first_get);

/// Returns whether the player's target body is contacting one of @a actor's sensors.
/// The body (0x7100738e70) has not been decompiled yet; only its signature is known.
bool isTgtBodyContactingSensorPlayer(ksys::act::Actor* actor);

/// Returns whether @a actor's body has been hit by the player.
/// The body (0x7100738df0) has not been decompiled yet; only its signature is known.
bool hasBodyHitFromPlayer(ksys::act::Actor* actor);

/// Returns whether bit 1 of the byte at offset 0x8 of the chemical object @a obj is set.
/// The body (0x71006f5934) has not been decompiled yet; only its signature is known.
bool isChemicalFlag2Set(ksys::chm::Object* obj);

/// Adds the chemical object @a obj to the chemical world. Does nothing if @a obj is null.
/// The body (0x71006f5a80) has not been decompiled yet; only its signature is known.
void addChemicalToWorld(ksys::chm::Object* obj);

void disableAllChemicalPowers(ksys::act::Actor* actor);
void enableAllChemicalPowers(ksys::act::Actor* actor);

/// Returns the chemical type that @a actor's GParamList configures, or 0 if it has none.
/// The body (0x71006f5694) has not been decompiled yet; only its signature is known.
s32 getGParamChemicalType(ksys::act::Actor* actor);

/// Returns whether the chemical @a chemical currently has an active state for the chemical
/// @a type.
/// The body (0x71006f594c) has not been decompiled yet; only its signature is known.
bool isChemicalStateActiveForType(s32 type, ksys::act::Chemical* chemical);

/// Returns whether the actor referenced by the held state @a state is moving faster than 1 m/s.
/// The body (0x7100e502b8) has not been decompiled yet; only its signature is known.
bool isActorSpeedAboveOne(HeldState* state);

/// Makes @a actor eat the actor named @a name; the name is the same-group name of the eaten
/// actor.
/// The body (0x7100e80bcc) has not been decompiled yet; only its signature is known.
void onEatActor(ksys::act::Actor* actor, const sead::SafeString& name);

/// Emits the horse soothe XLink on @a actor if it is a rideable, using @a name as the name of the
/// actor that was eaten.
/// The body (0x7100e80d18) has not been decompiled yet; only its signature is known.
void emitSootheXLinkIfRidden(ksys::act::Actor* actor, const sead::SafeString& name);

/// Returns whether @a actor considers @a target a favourite target to eat; used by the child
/// selectors that pick the held or favoured actor.
/// The body (0x710073a010) has not been decompiled yet; only its signature is known.
bool isFavoriteEatTarget(ksys::act::Actor* actor, ksys::act::BaseProc* target);

/// Toggles the "priest boss free moving" state of @a actor; @a free_moving selects whether the
/// boss's body is moved by the character controller.
/// The body (0x710071e0d8) has not been decompiled yet; only its signature is known.
void setPriestBossFreeMoving(bool free_moving, ksys::act::Actor* actor);

/// Writes the height of the grass at @a pos to @a height and returns whether @a pos is in grass:
/// 0 if there is no grass at @a pos, 1 if there is, and 2 if the grass also satisfies an extra
/// state condition.
/// The body (0x710072c278) has not been decompiled yet; only its signature is known.
s32 getGrassHeightIfPosInGrass(f32* height, const sead::Vector3f& pos);

/// Returns whether the target body group of the actor referenced by @a accessor is inactive.
/// The body (0x71006e368c) has not been decompiled yet; only its signature is known.
bool isTgtBodyGroupInactiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                 bool require_motion_flag_1_to_be_unset);

/// Returns whether the actor referenced by @a accessor has a damage manager and no "Effect"
/// damage reaction for the Arrow attack material. Returns true when there is no damage manager.
/// The body (0x71006e3cec) has not been decompiled yet; only its signature is known.
bool hasNoDamageReactionEffectForArrowMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Updates the facial animation of the NPC @a npc from the animation currently playing on the
/// horse @a horse. The body (0x7100713ff4) has not been decompiled yet; only its signature is
/// known.
void updateNpcRiderFaceFromHorseAS(ksys::act::Actor* npc, ksys::act::Actor* horse);

/// @return the scale that the EnemyRace parameter of @a actor assigns to the weapon type
///         @a weapon_type (0..4), or 1.0 if it cannot be determined.
/// The body (0x710072d86c) has not been decompiled yet; only its signature is known.
f32 getEnemyRaceWeaponScaleByType(ksys::act::Actor* actor, const s32* weapon_type);

/// Sets the "IsPlayerPut" AI tree variable of @a actor, which marks the actor as having been put
/// down by the player.
/// The body (0x7100731000) has not been decompiled yet; only its signature is known.
bool setAITreeVarIsPlayerPut(ksys::act::Actor* actor, bool value);

/// Writes to @a out a position offset from @a actor perpendicular to the direction from the actor
/// to its home position.
/// The body (0x71002c64a0) has not been decompiled yet; only its signature is known.
void calcPosOffsetPerpToHomeDir(sead::Vector3f* out, ksys::act::Actor* actor);

/// Returns whether @a mask is a soil, sand or heavy sand material.
/// The body (0x71006f1e70) has not been decompiled yet; only its signature is known.
bool isMaterialSoilSandOrHeavySand(const ksys::phys::MaterialMask& mask);

}  // namespace uking::act

namespace uking::act {

struct RefPosVibrateCheckerData;

/// Updates the position history and the stuck timer of @a checker with @a pos.
void updateRefPosVibrateChecker(RefPosVibrateCheckerData* checker, const sead::Vector3f& pos);

/// Turns @a vec toward @a target, using a linear approach if either vector is zero.
bool chaseVecFrameRateAdjusted(sead::Vector3f* vec, const sead::Vector3f& target, f32 rate,
                               f32 max_step, f32 min_step);

/// Moves @a out toward @a target, limiting the step so that the movement is independent of the
/// frame rate. The body (0x710002fac8) has not been decompiled yet; only its signature is known.
bool approachVec3FrameRateAdjusted(sead::Vector3f* out, const sead::Vector3f& target, f32 rate,
                                   f32 max_step, f32 min_step);

/// Sets the warp effect value of @a actor's model effect and applies it to the actors linked to
/// @a actor as well when @a apply_to_linked is set. The body (0x71002c67e8) has not been
/// decompiled yet; only its signature is known.
void setWarpEffectValueWithLinkedEnemies(ksys::act::Actor* actor, f32 value, bool apply_to_linked);

/// Sets the activation state of the site boss parts actors linked to @a actor: @a hide hides the
/// actor, @a hide_parts picks which message the parts actors are sent, and
/// @a enable_xlink_effects sets the effects flag of the actor's XLink handle.
/// The body (0x71002c65dc) has not been decompiled yet; only its signature is known.
void setSiteBossPartsActivation(ksys::act::Actor* actor, bool hide, bool hide_parts,
                                bool enable_xlink_effects);

/// Sets the activation state of the site boss parts actors linked to @a actor, enabling the
/// actor's XLink effects when it is not hidden.
/// The body (0x71002c65c8) has not been decompiled yet; only its signature is known.
void setSiteBossPartsActivation(ksys::act::Actor* actor, bool hide, bool hide_parts);

/// Returns the pointer stored in @a actor's AI tree variable @a key, or nullptr if the actor has
/// no AI or the variable does not exist.
/// The body (0x710073d4d4) has not been decompiled yet; only its signature is known.
void* getRootAiTreeVariable(ksys::act::Actor* actor, const sead::SafeString& key);

/// Looks up the "<same group actor>_DispNameFlag" game data flag of @a actor_name and writes it
/// to @a out. @return whether the flag exists.
/// The body (0x71007131fc) has not been decompiled yet; only its signature is known.
bool getNpcDispNameFlag(const sead::SafeString& actor_name, bool* out);

/// Returns whether @a actor can eat the actor referenced by @a link; @a type selects which tag
/// sets are accepted, and a negative value accepts all of them.
/// The body (0x7100739e24) has not been decompiled yet; only its signature is known.
bool isEatTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* link, s32 type);

}  // namespace uking::act

namespace ksys::act {

/// Fills @a pos with the actor's world position.
/// This is Actor::getWorldPos, which is still undecompiled and whose header is owned by another
/// task.
bool getActorPosition(Actor* actor, sead::Vector3f* pos);

}  // namespace ksys::act

namespace uking::action {

/// Writes @a actor's front direction projected onto the gravity plane to @a out.
/// The body (0x71000891c8) has not been decompiled yet; only its signature is known.
void getActorFrontOnGravityPlane(sead::Vector3f* out, ksys::act::Actor* actor);

}  // namespace uking::action
