#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <math/seadVectorFwd.h>
#include <prim/seadDelegate.h>

#include "Game/Actor/AI/aiASHoldEvent.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "Game/Actor/actWeapon.h"

namespace sead {
class Heap;
}

namespace ksys {
class Message;
}  // namespace ksys

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class AwarenessSource;
class BaseProc;
class BaseProcAccessor;
class BaseProcHandle;
class BaseProcLink;
class BoneControlSpine;
class DamageCallback;
namespace ai {
class ActionBase;
class Ai;
struct InlineParamPack;
}  // namespace ai
}  // namespace ksys::act

namespace ksys::map {
class Object;
}  // namespace ksys::map

namespace gsys {
class BoneAccessKeyEx;
}  // namespace gsys

namespace ksys::phys {
class RigidBody;
class CharacterController;
}  // namespace ksys::phys

namespace uking::act {
class ActorInstParams;
class AttentionBinder;
class DamageManagerBase;
class MessageReceiverLink;
class MessageSender;
class MessageSenderBroadCast;
class NavSearchControl;
class RearmingAttentionBinder;
}  // namespace uking::act

namespace uking::ai {

class AssassinBossIronBallAttack;
class BezierRailMove;
class BokoblinRestraint;
class BowShoot;
class BreathAttackEnemyBattle;
class ChemicalWeaponRoot;
class CliffStopEnemyNormal;
class DomesticNormal;
class DragonFireRoot;
class EnemyHide;
class EnemyMoveToGround;
class EnemyNoiseTarget;
class EnemyRecognizeTarget;
class EnemyRecognizeTargetBase;
class EnemyRoot;
class LandingChemicalBall;
struct ProcHandleLink;
class SiteBossShootNormalArrowRoot;
struct TargetInfo;

/// Clears the enemy's underwater-state flag and syncs it with the "in Hyrule Castle area" flag.
void syncIsInHyruleCastleAreaToAwarenessMaybe(EnemyRoot* root);

/// Solves for a launch velocity using the actor's gravity and a fixed elevation angle.
/// On failure @a out_velocity is left unchanged.
bool calcFixedAngleShootVelocity(sead::Vector3f* out_velocity, ksys::act::Actor* actor,
                                 const sead::Vector3f& displacement, f32 angle, f32 max_speed);

/// Computes a randomized launch velocity from @a from towards @a target and writes it to
/// @a out_velocity. @a dir is the (normalized) velocity of the launched part, @a pitch_yaw_min
/// and @a pitch_yaw_max hold the pitch and yaw limits, and @a speed, @a gravity_y and
/// @a min_speed parametrize the launch.
void calcRandomizedLaunchVelocityTowardTarget(sead::Vector3f* out_velocity,
                                              const sead::Vector3f* target,
                                              const sead::Vector3f* from, const sead::Vector3f* dir,
                                              const sead::Vector3f* pitch_yaw_min,
                                              const sead::Vector3f* pitch_yaw_max, f32 speed,
                                              f32 gravity_y, f32 min_speed);

/// Places the actor that @a handle references at @a pos with the rotation @a rot, sets its
/// velocity from @a velocity and @a ang_vel and attaches it to @a carrier.
void initCreatedActorTransformAndVelocity(ksys::act::BaseProcHandle* handle,
                                          ksys::act::Actor* carrier, const sead::Vector3f* pos,
                                          const sead::Matrix33f* rot,
                                          const sead::Vector3f* velocity,
                                          const sead::Vector3f* ang_vel);

/// Attaches @a actor to @a carrier as a grabbed/carried actor. @a grab_idx selects the grab
/// point of the carrier that the actor is attached to (the helper at 0x71011db1e4 switches over
/// the six grab point offsets).
void attachGrabbedActor(ksys::act::Actor* carrier, ksys::act::BaseProc* actor, s32 grab_idx);

/// Puts the actor referenced by @a actor into the "held" carried state.
void setCarriedStateHeldMaybe(ksys::act::BaseProc* actor);

/// Returns whether the actor referenced by @a actor is currently being carried.
bool isCarried(ksys::act::BaseProc* actor);

/// Returns whether the actor referenced by @a actor is in the "thrown" carried state.
bool isCarriedStateThrownMaybe(ksys::act::BaseProc* actor);

/// Returns whether the actor referenced by @a actor is in the "put down" carried state.
bool isCarriedStatePutMaybe(ksys::act::BaseProc* actor);

/// Returns whether the actor referenced by @a actor is in the "dropped" carried state.
bool isCarriedStateDroppedMaybe(ksys::act::BaseProc* actor);

/// Returns the velocity the actor referenced by @a actor will be thrown with, or the zero
/// vector if the actor has no carried state.
const sead::Vector3f* getCarriedThrowVelocityMaybe(ksys::act::BaseProc* actor);

/// Returns the name of the bone the actor referenced by @a actor is held by, or an empty string
/// if the actor is not carried.
const sead::SafeString* getCarriedBoneName(ksys::act::Actor* actor);

/// Returns the transformation matrix the actor referenced by @a actor is held with, or the
/// identity matrix if the actor is not carried.
const sead::Matrix34f* getCarriedMtx(ksys::act::Actor* actor);

/// Resets the carried state of the actor referenced by @a actor.
void resetCarriedStateMaybe(ksys::act::BaseProc* actor);

/// Attaches the actor in @a receiver's link to @a actor as a parent and resets @a actor's
/// carried state.
/// The body (0x710070b5a0) has not been decompiled yet; only its signature is known.
void attachToLinkedActorAndResetCarriedState(uking::act::MessageReceiverLink& receiver,
                                             ksys::act::Actor* actor);

/// Draws the debug line @a format (formatted using the remaining arguments) for @a pos in
/// @a color. The release build's body (0x710005a4c8) is an empty stub; only its signature is
/// known.
/// @param flags pointer to a 4-byte value that the original passes through unchanged; it points
///        to a zero u32 at both call sites, so its meaning is not known.
void debugPrintMaybe(const u32* flags, const sead::Vector3f& pos, const sead::Color4f& color,
                     const char* format, ...);

/// Returns whether the ray from @a action's bone to the actor above it is clear of the ground.
bool isGroundRayFromBoneToAboveActorClear(ksys::act::ai::ActionBase* action);

/// Returns whether @a actor is expected to hit the ground during this frame.
/// The body (0x71005e1064) has not been decompiled yet; only its signature is known.
bool willHitGroundThisFrame(ksys::act::Actor* actor);

/// Returns a speed ratio based on the clear distance along the actor's horizontal velocity.
f32 raycastNavMeshAlongVelocityMaybe(ksys::act::Actor* actor);

/// Returns whether actor spawning is currently blocked.
bool isActorSpawnBlocked();

/// Returns whether the actor of @a ai has taken damage from the player or a player arrow.
bool isDamageFromPlayerOrArrow(ksys::act::ai::Ai* ai);

/// Creates the bullet actor fired by the landing chemical ball @a ai and stores it on the AI.
/// @return whether the actor was created successfully.
/// The body (0x71004737b0) has not been decompiled yet; only its signature is known.
bool createAttackBulletActor(LandingChemicalBall* ai);

/// Returns the horse that @a actor is riding, or nullptr.
ksys::act::Actor* getRideHorseActor(ksys::act::Actor* actor);

/// Returns whether the weapon equipped in slot @a weapon_idx of @a actor has attack information.
/// The body (0x71005daa70) has not been decompiled yet; only its signature is known.
bool equippedWeaponHasAttackInfo(ksys::act::Actor* actor, s32 weapon_idx);

/// Checks a combat actor's watchman equipment (0x71005d9e68).
bool combatActorHasWatchmanEquipWeapon(ksys::act::Actor* actor);

/// Returns whether @a actor has a current enemy target.
bool hasEnemyTarget(ksys::act::Actor* actor);

/// Returns whether @a pos lies in an area where auto-placement is disabled.
bool isPosInNonAutoPlacementArea(const sead::Vector3f& pos);

/// Returns whether @a actor's position lies in an area where auto-placement is disabled.
bool isActorInNonAutoPlacementArea(ksys::act::Actor* actor);

/// Returns the enemy target state of @a actor, or 0 if it has none. The meaning of the values
/// is not known yet; 2 and 3 are the states in which a Lynel shoots arrows normally.
/// The body (0x71005d9744) has not been decompiled yet; only its signature is known.
s32 getEnemyTargetStateMaybe(ksys::act::Actor* actor);

/// Returns the link to the actor's current enemy target, or nullptr if there is none.
ksys::act::BaseProcLink* getEnemyTargetLink(ksys::act::Actor* actor);

/// Returns the link to the actor's current enemy target, or an empty link if there is none.
ksys::act::BaseProcLink* getEnemyTargetLinkOrEmpty(ksys::act::Actor* actor);

/// Returns whether the player that @a actor is currently targeting is aiming at it. @a angle is
/// the angle around the actor that the aim direction has to fall into; @a is_guard_end selects
/// the narrower set of player states that count as aiming when checking whether a guard ends.
/// The body (0x71005e0aac) has not been decompiled yet; only its signature is known.
bool isTargetPlayerAimingAtEnemyMaybe(ksys::act::Actor* actor, f32 angle, bool is_guard_end);

/// The empty link returned by the "or empty" target-link accessors when there is no target.
extern ksys::act::BaseProcLink sEmptyTargetLink;

/// Returns whether the hold time of @a root is over. The bool argument is unused by the original.
/// The body (0x7100588164) has not been decompiled yet; only its signature is known.
bool checkHoldTimeOver(SiteBossShootNormalArrowRoot* root, bool);

/// Returns the noticed actor links of @a actor if it is an enemy or an NPC, or nullptr.
uking::act::NoticedActorLinks* getEnemyOrNpcNoticedActorLinks(ksys::act::Actor* actor);

/// Sets the NPC's threat reaction flag, tested by NPCRoot (0x71005d7518).
void setNpcThreatReactionEnabledMaybe(ksys::act::Actor* actor, bool enabled);

/// Returns whether the NPC referenced by @a link has the NPC flag bit 2000 set.
/// The body (0x71005d777c) has not been decompiled yet; only its signature is known.
bool isLinkedNpcFlagBit2000Set(ksys::act::BaseProcLink* link);

/// Adds the player's position, or zero if no player is linked. Returns whether a player was linked.
bool addPlayerPosToParamPack(ksys::act::ai::InlineParamPack* pack, const char* key);

/// Returns the position of the actor's current enemy target.
const sead::Vector3f* getEnemyTargetPos(ksys::act::Actor* actor);

/// Writes the horizontal facing direction towards the enemy target of @a actor to @a out, or
/// the actor's own facing direction if the target is not the player or there is no target.
/// @return whether a non-zero direction was written.
/// The body (0x71005d9a20) has not been decompiled yet; only its signature is known.
bool calcEnemyTargetFacingDirXZMaybe(sead::Vector3f* out, ksys::act::Actor* actor);

/// Returns the position at which @a actor noticed its enemy target, or the zero vector if there
/// is none.
/// The body (0x71005d98d8) has not been decompiled yet; only its signature is known.
const sead::Vector3f* getEnemyNoticePos(ksys::act::Actor* actor);

/// Returns whether the player is farther than 100 units from @a actor.
/// The body (0x71005e0384) has not been decompiled yet; only its signature is known.
bool isPlayerFartherThan100(ksys::act::Actor* actor);

/// Returns the transformation matrix of the actor's current enemy target.
const sead::Matrix34f* getEnemyTargetMtx(ksys::act::Actor* actor);

/// Writes to @a pos the point at @a dist along the horizontal direction from the anchor object
/// named @a anchor_name towards @a actor, or the actor's home position if no such anchor exists.
/// The body (0x71005df270) has not been decompiled yet; only its signature is known.
void calcAnchorOffsetTargetPos(sead::Vector3f* pos, ksys::act::Actor* actor,
                               const sead::SafeString& anchor_name, f32 dist);

/// Returns whether the actor's enemy target is riding (e.g. a horse).
bool isEnemyTargetRiding(ksys::act::Actor* actor);

/// Returns whether the actor's enemy target is swimming.
/// The body (0x71005d91a0) has not been decompiled yet; only its signature is known.
bool isEnemyTargetSwimming(ksys::act::Actor* actor, f32 dist);

/// Returns whether the actor's enemy target is the player.
/// The body (0x71005d8fbc) has not been decompiled yet; only its signature is known.
bool isEnemyTargetPlayer(ksys::act::Actor* actor);

/// Returns the link to an aware player actor near @a actor, or the dummy link if there is none.
ksys::act::BaseProcLink* findAwarePlayerInNearRange(ksys::act::Actor* actor);

/// Returns the nav search control of @a actor if it is an enemy, or nullptr.
/// The body (0x71005e2bcc) has not been decompiled yet; only its signature is known.
uking::act::NavSearchControl* getEnemyNavSearchControl(ksys::act::Actor* actor);

/// Sets the navigation search request flag if @a actor is an enemy (0x71005e2c58).
void requestEnemyNavSearchControl(ksys::act::Actor* actor);

/// Returns the position of the actor's current enemy target that the actor should pay attention
/// to, or the zero vector if there is no target.
const sead::Vector3f* getEnemyTargetAttentionPos(ksys::act::Actor* actor);

/// Returns the center position of the actor's current enemy target, or the zero vector if there
/// is no target.
const sead::Vector3f* getEnemyTargetCenterPos(ksys::act::Actor* actor);

/// Returns the velocity of the actor's current enemy target, or the zero vector.
const sead::Vector3f* getEnemyTargetVelocity(ksys::act::Actor* actor);

/// Returns whether @a actor is a dungeon enemy that should be annihilated.
bool isAnnihilateDungeonEnemy(ksys::act::Actor* actor);

/// Emits the "Stop" sound (and vibration) for a dungeon object that finished moving.
void playDungeonStopSoundAndVibration(ksys::act::Actor* actor, s32 pattern, bool clockwise,
                                      ksys::map::Object* obj, f32 power, f32 range);

/// Fills @a pos with the world position of the actor referenced by @a link.
void getActorPos(sead::Vector3f* pos, ksys::act::BaseProcLink* link);

/// Makes the actor emit a noise of the given level, optionally making it audible to others.
void emitNoise(f32 noise_level, ksys::act::Actor* actor, bool emit_immediately, bool force);

/// Computes the horizontal direction perpendicular to @a dir for the given rigid body.
void calcHorizontalSideDir(sead::Vector3f* out, ksys::phys::RigidBody* body,
                           const sead::Vector3f& dir);

/// Computes the vertical speed to use while the actor floats on the water surface.
/// The body (0x71005df820) has not been decompiled yet; only its signature is known.
void calcFloatVerticalSpeed(f32 velocity_y, f32 water_depth, f32 float_depth, f32 in_water_depth,
                            f32 float_radius, f32 float_cycle_time, f32 max_vertical_speed,
                            f32* out);

/// Resets the actor's enemy target.
void resetEnemyTarget(ksys::act::Actor* actor);

/// Resets the forced LOD state used for enemy sight checks.
/// The body (0x71005e21e8) has not been decompiled yet; only its signature is known.
void resetEnemyLODCount(ksys::act::Actor* actor);

/// Returns whether the enemy is forced to stay in the tired state because it cannot see its
/// target (used to drop chase actions while LOD forces the actor to look elsewhere).
/// The body (0x71005e2068) has not been decompiled yet; only its signature is known.
bool isEnemyForceTiredNoSightLOD(ksys::act::Actor* actor);

/// Offsets @a pos upwards by the bone height controlled by the actor's bone-control data.
/// The body (0x71005db198) has not been decompiled yet; only its signature is known.
void addBoneControlBoneHeightToPos(sead::Vector3f& pos, ksys::act::Actor* actor);

/// Returns whether the player is aiming at @a actor within @a aimed_angle and @a bow_range, so
/// the actor should try to avoid the shot.
bool shouldAvoidTargetPlayerMaybe(bool* should_avoid, ksys::act::Actor* actor, f32 aimed_angle,
                                  f32 bow_range, gsys::BoneAccessKeyEx* bone_access_key,
                                  bool use_bone_height);

/// Makes the actor look at the given world-space position.
void setBoneControlLookAtPos(ksys::act::Actor* actor, const sead::Vector3f& pos);

/// Sets the battle look-at target and updates the two spine tracking flags.
void setBoneControlLookAtPosWithFlags(ksys::act::Actor* actor, const sead::Vector3f& pos, bool,
                                      bool);
void clearBoneControlLookAtPosFlag10Maybe(ksys::act::Actor* actor);

/// When requested, compensate the current neck angle for the change in offset.
void setBoneControlOffsetAngleLR(ksys::act::Actor* actor, f32 angle, bool compensate);
void setBoneControlOffsetAngleUD(ksys::act::Actor* actor, f32 angle, bool compensate);

/// Makes the actor look at the given world-space position, applying the look-at offset.
void setBoneControlLookAtPosWithOffset(ksys::act::Actor* actor, const sead::Vector3f& pos);

/// Makes the actor's neck (without rotating the body) look at the given world-space position,
/// applying the look-at offset.
void setBoneControlNeckOnlyLookAtPosWithOffsetMaybe(ksys::act::Actor* actor,
                                                    const sead::Vector3f& pos);

/// Stops the actor from looking at a target.
void clearBoneControlLookAt(ksys::act::Actor* actor);

/// Pauses spine and eye tracking (0x71005db41c).
void pauseActorBoneControl(ksys::act::Actor* actor);

/// Restores the actor's bone control after the look-at target has been cleared.
void resumeActorBoneControl(ksys::act::Actor* actor);

/// Stops the actor's neck (without rotating the body) from looking at a target.
void clearBoneControlNeckOnlyLookAtMaybe(ksys::act::Actor* actor);

/// Changes the keyframed state of the named ragdoll bone, if present.
void setRagdollBoneKeyframed(ksys::act::Actor* actor, const sead::SafeString& name, bool keyframed);

/// Sends a broadcast message to the actor linked to the given tracked link.
bool sendMessageToRegistedBroadCastTag(ksys::act::Actor* actor, uking::act::MessageSender* sender,
                                       ksys::act::BaseProcLink* link);

/// Sends @a sender's message to every actor linked to @a actor whose unit config name matches
/// @a name. When @a name is null, every linked actor receives the message.
/// The body (0x71005e1630) has not been decompiled yet; only its signature is known.
void sendMessageToLinkedActorsByName(ksys::act::Actor* actor, uking::act::MessageSender* sender,
                                     const char* name);

/// Registers the actor linked to `link` as the actor's enemy target, using the given transform.
void setEnemyTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* link,
                    const sead::Matrix34f* mtx, const sead::Vector3f* pos);

/// Returns the first slot containing a shield, or -1 if none does (0x71005db96c).
s32 findShieldSlotIndex(ksys::act::Actor* actor);

/// Checks for a weapon in calc state whose slot's active flag is clear (0x71005db904).
bool isEquippedWeaponDrawnMaybe(ksys::act::Actor* actor, s32 weapon_idx);

/// Returns the weapon type id of the weapon the actor has equipped in slot @a slot, or -1 if
/// there is none.
/// The body (0x71005dbb60) has not been decompiled yet; only its signature is known.
s32 getEquippedWeaponTypeBySlot(ksys::act::Actor* actor, s32 slot);

/// Tests the weapon slot's active flag on combat actors and NPCs (0x71005db7e4).
bool isWeaponHolsteredMaybe(ksys::act::Actor* actor, s32 slot);

/// Deregisters @a callback from @a actor's damage manager if it is still registered.
/// @return whether the callback was registered and got removed.
bool removeDamageCallbackTiming(ksys::act::Actor* actor, ksys::act::DamageCallback* callback);

/// Registers @a callback for the damage event @a event_id on @a actor.
void addDamageCallback(ksys::act::Actor* actor, s32 event_id, ksys::act::DamageCallback* callback);

/// Returns the actor's spine bone control, or nullptr if the actor has no bone control.
/// The body (0x71005db0ec) has not been decompiled yet; only its signature is known.
ksys::act::BoneControlSpine* getActorBoneControlSpine(ksys::act::Actor* actor);

/// Loads the four part parameters of the part at @a index into @a params, which points to four
/// consecutive strings ("PartsKey%d", "RigidBodyName%d", "EntitySensorName%d" and
/// "ModelMatrialName%d").
/// The body (0x71005e1be8) has not been decompiled yet; only its signature is known.
void loadPartsParamsByIndex(void* params, const ksys::act::ai::ActionBase* action, s32 index);

/// Returns whether the actor referenced by @a link cannot be caught (grabbed) by @a actor.
bool isCatchTargetUncatchable(ksys::act::BaseProcLink* link, f32 dist, f32 speed, f32 angle,
                              ksys::act::Actor* actor);

/// Equips @a weapon as @a actor's weapon in slot @a weapon_idx.
/// @return whether the weapon could be equipped.
/// The body (0x71005d8a30) has not been decompiled yet; only its signature is known.
bool equipWeaponActor(ksys::act::Actor* actor, ksys::act::Actor* weapon, s32 weapon_idx);

/// Returns whether the AS trigger event with the given id fired for @a actor, queried on the
/// sequence at (@a seq_set_idx, @a seq_idx) of the actor's AS list.
bool checkASTriggerEvent(ksys::act::Actor* actor, s32 event_id, const void* arg, s32 seq_set_idx,
                         s32 seq_idx);

/// Returns whether the AS hold event with the given id has started for @a actor, writing the
/// event's name and duration to @a event. The event is queried on the sequence at
/// (@a seq_set_idx, @a seq_idx) of the actor's AS list.
bool checkASHoldEventStart(ksys::act::Actor* actor, s32 event_id, ASHoldEvent* event,
                           s32 seq_set_idx, s32 seq_idx);

/// Returns whether the AS hold event with the given id has ended for @a actor, writing the
/// event's name and duration to @a event. The event is queried on the sequence at
/// (@a seq_set_idx, @a seq_idx) of the actor's AS list.
bool checkASHoldEventEnd(ksys::act::Actor* actor, s32 event_id, ASHoldEvent* event, s32 seq_set_idx,
                         s32 seq_idx);

/// Returns the actor of the weapon equipped in slot @a weapon_idx, or nullptr if there is none.
ksys::act::Actor* getEquippedWeaponByIdx(ksys::act::Actor* actor, s32 weapon_idx);

/// Makes @a actor draw the weapon equipped in slot @a weapon_idx.
void drawWeapon(ksys::act::Actor* actor, s32 weapon_idx);

/// Asks @a actor's equipped weapon in slot @a weapon_idx to perform @a request's action.
void requestEquippedWeaponAction(ksys::act::Actor* actor, s32 weapon_idx,
                                 const uking::act::Weapon::ActionRequest& request);

/// Asks @a actor's equipped weapon in slot @a weapon_idx to perform @a action.
/// This shorthand is inlined at every call site; the original has no out-of-line instance.
inline void requestEquippedWeaponAction(ksys::act::Actor* actor, s32 weapon_idx, s32 action) {
    uking::act::Weapon::ActionRequest request;
    request.action = action;
    requestEquippedWeaponAction(actor, weapon_idx, request);
}

/// Asks @a actor's equipped weapon in slot @a weapon_idx to shoot an arrow in the direction
/// @a dir, from @a pos if it is not null. The arrow is linked to @a link if it is not null.
/// @param action_arg the action argument for the weapon's action request
/// @param value the value for the weapon's action request
/// The body (0x71005d80fc) has not been decompiled yet; only its signature is known.
void requestEquippedWeaponShootArrow(ksys::act::Actor* actor, s32 weapon_idx,
                                     const sead::Vector3f* dir, s32 action_arg,
                                     const sead::Vector3f* pos, const ksys::act::BaseProcLink* link,
                                     f32 value);

/// Returns whether @a actor's equipped weapon in slot @a weapon_idx has an arrow nocked.
bool isEquippedWeaponArrowNocked(ksys::act::Actor* actor, s32 weapon_idx);

/// Returns whether @a actor's equipped weapon in slot @a weapon_idx has an arrow nocked in
/// the first nocked state. Unlike isEquippedWeaponArrowNocked this is not satisfied in the
/// second nocked state.
bool isEquippedWeaponArrowNockedState1Maybe(ksys::act::Actor* actor, s32 weapon_idx);

/// Returns whether @a actor's equipped weapon in slot @a weapon_idx is prepared to fire.
bool isEquippedWeaponPreparedMaybe(ksys::act::Actor* actor, s32 weapon_idx);

/// Returns whether @a actor can perform a backwards swift attack against a target that is within
/// @a dist and @a angle (in radians) of it.
bool canBackSwiftAttack(f32 dist, f32 angle, ksys::act::Actor* actor);

/// Returns whether @a actor is not holding any weapon.
bool isUnarmed(ksys::act::Actor* actor);

/// Makes @a actor hold its weapon of the given kind (used to put weapons back after an event).
void requestHoldWeapon(ksys::act::Actor* actor, s32 type);

/// Returns whether @a actor has a damage hit from an enemy that is still pending.
bool hasEnemyPendingDamageHitMaybe(ksys::act::Actor* actor);

/// Tells @a actor's attack action that the player just avoided one of its attacks, using the
/// given side and back bounds and the angle of the attack.
void notifyPlayerJustAvoidOnAttackAS(ksys::act::Actor* actor, s32 event_type, f32 side_dist,
                                     f32 back_dist, f32 angle);

/// Returns whether the attack AS event identified by @a as_name has started for @a actor. The
/// event is looked up on the sequence at (@a seq_set_idx, @a seq_idx) of the actor's AS list.
bool checkASAttackEventStart(ksys::act::Actor* actor, const sead::SafeString* as_name,
                             s32 seq_set_idx, s32 seq_idx);

/// Returns whether the attack AS event identified by @a as_name is active for @a actor. The
/// event is looked up on the sequence at (@a seq_set_idx, @a seq_idx) of the actor's AS list.
bool checkASAttackEventActive(ksys::act::Actor* actor, const sead::SafeString* as_name,
                              s32 seq_set_idx, s32 seq_idx);

/// Returns whether the attack AS event identified by @a as_name has ended for @a actor. The
/// event is looked up on the sequence at (@a seq_set_idx, @a seq_idx) of the actor's AS list.
bool checkASAttackEventEnd(ksys::act::Actor* actor, const sead::SafeString* as_name,
                           s32 seq_set_idx, s32 seq_idx);

/// Returns whether any of the attack AS events identified by @a as_name is active for @a actor on
/// the sequence at (@a seq_set_idx, @a seq_idx). @a only_active is forwarded to the AS event
/// lookup; when it is set, sequences whose animation weight is zero are skipped.
bool checkASAttackEventActiveAny(ksys::act::Actor* actor, const sead::SafeString* as_name,
                                 s32 seq_set_idx, s32 seq_idx, bool only_active);

/// Writes the first comma-separated token of @a in to @a out.
/// @return whether a token was written.
bool getFirstCommaToken(sead::BufferedSafeStringBase<char>* out, const sead::SafeString& in);

/// Writes the second comma-separated token of @a in to @a out if present.
bool getSecondCommaToken(sead::BufferedSafeStringBase<char>* out, const sead::SafeString& in);

/// Returns whether the hold attack AS event @a event_id is active for @a actor and stores the
/// active attack state name on @a as_name. The event is looked up on the sequence at
/// (@a seq_set_idx, @a seq_idx) of the actor's AS list.
bool checkASHoldEventActive(ksys::act::Actor* actor, s32 event_id, sead::SafeString* as_name,
                            s32 seq_set_idx, s32 seq_idx);

/// Makes @a actor's equipped weapon in slot @a weapon_idx start the attack described by the
/// direction type parsed from @a as_name. @a type is stored as the action argument of the
/// weapon's pending data and @a flag, when it is not null, as its flag. @a attack_flag0 through
/// @a attack_flag3, @a value and @a rate fill in the remaining fields of that pending data.
void attackWithDirTypeString(ksys::act::Actor* actor, s32 weapon_idx, s32 type,
                             const sead::SafeString* as_name, const bool* flag, s32 attack_flag0,
                             s32 attack_flag1, s32 attack_flag2, s32 attack_flag3, f32 value,
                             f32 rate);

/// Makes @a actor's equipped weapon in slot @a weapon_idx start the attack described by the
/// direction type parsed from @a as_name. @a type is stored as the action argument of the
/// weapon's pending data and @a flag, when it is not null, as its flag. @a attack_flag0, @a value
/// and @a rate fill in the remaining fields of that pending data.
void startWeaponAttackWithDirMaybe(ksys::act::Actor* actor, s32 weapon_idx, s32 type,
                                   const sead::SafeString* as_name, const bool* flag,
                                   s32 attack_flag0, f32 value, f32 rate);

/// Queues the attack described by @a data on @a actor's equipped weapon in slot @a weapon_idx.
void setEquippedWeaponPendingData(ksys::act::Actor* actor, s32 weapon_idx,
                                  const ksys::act::WeaponBase::PendingData* data);

/// Returns whether @a actor is placed on a rail that has at least one point.
/// The body (0x71005d9f04) has not been decompiled yet; only its signature is known.
bool hasPlacementRails(ksys::act::Actor* actor);

/// Returns whether @a actor should warp back to its placement rail because of its LOD.
/// The body (0x71005e2128) has not been decompiled yet; only its signature is known.
bool isEnemyForceWarpReturnLOD(ksys::act::Actor* actor);

/// Drops every weapon held by @a actor, giving each one the velocity @a drop_velocity.
/// @a spins, @a from_hand, @a drop_params and @a flag are forwarded to the weapon's drop
/// routine; they have the same meaning as the matching arguments of WeaponBase::requestDropAtPos.
/// @return whether the actor was a CombatActor or NPC that the weapons could be dropped from.
/// The body (0x71005d8748) has not been decompiled yet; only its signature is known.
bool dropAllWeapons(ksys::act::Actor* actor, const sead::Vector3f* drop_velocity, bool spins,
                    bool from_hand, void* drop_params, bool flag);

/// Makes the model unit at @a visible_idx visible and the model unit at @a hidden_idx invisible.
/// The body (0x71005e01cc) has not been decompiled yet; only its signature is known.
void switchModelUnitVisibility(ksys::act::Actor* actor, s32 visible_idx, s32 hidden_idx);

/// Returns whether every iron ball parts actor of @a ai exists and none of them is in the
/// "alert but not aware" state, and at least one of them is aware.
bool areAssassinBossPartsActorsReadyMaybe(AssassinBossIronBallAttack* ai);

/// Returns whether any of @a ai's iron ball parts actors is currently grabbed by the Magnesis
/// rune.
bool isAnyAssassinBossPartsActorMagneGrabbed(AssassinBossIronBallAttack* ai);

/// Creates the parts bullet actor named @a bullet_name for the @a parts_name_prefix@a index
/// parts actor of @a ai, unless that parts actor already exists.
void createActorPartsBulletActor(ksys::act::ai::Ai* ai, const sead::SafeString& parts_name_prefix,
                                 const sead::SafeString& bullet_name, s32 index, sead::Heap* heap);

/// Returns whether the point @a pos is within @a angle radians of @a actor's forward direction,
/// projected onto the plane perpendicular to the actor's gravity direction.
bool isPosWithinActorFrontAngleOnGravityPlane(f32 angle, const sead::Vector3f* pos,
                                              ksys::act::Actor* actor);

/// Starts @a ai's rail mover at the given @a progress along the rail that @a ai is placed on.
void startRailAtPosForward(BezierRailMove* ai, f32 progress);

/// Creates the rock weapon that @a ai throws and switches it to the "威嚇" (intimidate) child.
void createRockWeaponAndIntimidate(BokoblinRestraint* ai);

/// Retries the creation of @a ai's rock weapon and switches to the "投石" (throw stone) child
/// once it is ready.
/// @return whether the actor switched to the throw stone child.
bool updateRockWeaponCreation(BokoblinRestraint* ai);

/// Creates the extra arrow actors for @a ai's bow (multi-shot or rapid-fire).
/// @param delete_existing whether the existing arrow handles should be deleted first.
void createBowExtraArrowActors(BowShoot* ai, bool delete_existing);

/// Adds @a ai's explosion parameters (attack power, scale time, range and scale) to @a params.
void addExplosionInstParams(BreathAttackEnemyBattle* ai, uking::act::ActorInstParams* params);

/// Hands the get-item message over to @a binder, which checks whether the get-item demo can be
/// played for @a actor (or for @a other_actor when it is not null).
/// The body (0x71005e0420) has not been decompiled yet; only its signature is known.
bool handleGetItemMessage(const ksys::Message& message, uking::act::RearmingAttentionBinder& binder,
                          ksys::act::Actor* actor, ksys::act::Actor* other_actor);

/// Starts physics-driven throwing for @a actor using the given damage and reaction level.
/// @a is_guardable and @a is_guarantee are taken from the action's static parameters.
/// @a thrown_flag_bit3 and @a thrown_flag_bit4 are stored in bits 3 and 4 of the thrown flag
/// byte of the actor's physics user tag; what those two bits stand for is not known yet (only
/// WillBallAttack sets bit 3, every other caller passes false for both).
void startThrownPhysics(ksys::act::Actor* actor, s32 damage, s32 reaction_level, bool is_guardable,
                        bool is_guarantee, bool thrown_flag_bit3, bool thrown_flag_bit4);

/// Stops physics-driven throwing for @a actor.
void stopThrownPhysics(ksys::act::Actor* actor);

/// Writes the velocity that @a actor would get if it were thrown right now to @a velocity: the
/// carried throw target velocity set by the player, corrected by the actor's gravity.
/// Returns whether a throw target velocity was set on the actor's held state.
/// The body (0x71005dc8ac) has not been decompiled yet; only its signature is known.
bool calcCarriedThrowVelocity(ksys::act::Actor* actor, sead::Vector3f* velocity);

/// Draws the debug text @a format (formatted using the remaining arguments) at @a pos, in
/// @a color and with the given @a scale.
/// The body (0x71003c7ad8) is an empty stub in the original binary; only its signature is known,
/// and none of the parameters is read by it.
/// @param draw_flags pointer to a 4-byte value that the original passes through unchanged; it
///        points to a zero u32 at the call site in EquipStand::calc_() and to a stack u32 holding
///        0x400000 in MapFieldTiles::drawMapFieldDebug(), so its meaning is not known yet
/// The fourth argument is not known either (90 at the EquipStand::calc_() call sites and 1 in
/// MapFieldTiles::drawMapFieldDebug()), so it is left unnamed.
void drawDebugTextMaybe(const u32* draw_flags, const sead::Vector3f& pos,
                        const sead::Color4f& color, s32, const char* format, f32 scale, ...);

/// Deletes @a actor and creates the drop/emit objects for it, forwarding @a emit_type to
/// Actor::deleteAndCreateDropAndEmit. Does nothing for actors that are already being deleted or
/// that have no emit to perform.
void callDeleteAndCreateDropAndEmit(ksys::act::Actor* actor, int emit_type);

/// Converts the actor's "DieType" parameter @a die_type to the state stored in DieInfo.
s32 getDieStateFromType(s32 die_type);

/// Writes the direction the damage that hit @a actor came from to @a out. When @a damage_mgr is
/// not null the direction is queried from it, otherwise it is derived from the actor's velocity;
/// in both cases the result falls back to the backward direction.
/// The body (0x71005e2318) has not been decompiled yet; only its signature is known.
void getDamageImpactDir(sead::Vector3f* out, ksys::act::Actor* actor,
                        uking::act::DamageManagerBase* damage_mgr);

/// Writes the direction the damage that hit @a actor came from to @a out. When @a damage_mgr is
/// not null the direction is queried from it, otherwise it is derived from the actor's velocity;
/// in both cases the result falls back to the backward direction.
/// The body (0x71005e242c) has not been decompiled yet; only its signature is known.
void getDamageImpactDirOrBackwardMaybe(sead::Vector3f* out, ksys::act::Actor* actor,
                                       uking::act::DamageManagerBase* damage_mgr);

/// Computes the velocity of @a actor plus @a dir scaled by @a impulse and writes the result to
/// @a out.
/// The body (0x71005e22d4) has not been decompiled yet; only its signature is known.
void calcVelocityPlusImpulse(sead::Vector3f* out, ksys::act::Actor* actor,
                             const sead::Vector3f* dir, f32 impulse);

/// Applies the ground material to @a actor's model and returns whether it succeeded. @a
/// is_in_ground selects the ground ray's direction, @a offset shifts its start along the actor's
/// up axis and @a scale scales the ray's displacement.
/// The body (0x71005dd1cc) has not been decompiled yet; only its signature is known.
bool applyGroundMaterialToModelMaybe(ksys::act::Actor* actor, bool is_in_ground, f32 offset,
                                     f32 scale);

/// Applies the mimic material @a material to @a actor's model and equipped weapons, faded in by
/// @a ratio.
/// The body (0x71005dd27c) has not been decompiled yet; only its signature is known.
void applyMimicMaterialToModelAndWeapons(ksys::act::Actor* actor, s32 material, f32 ratio);

/// Returns whether the remote bomb @a actor can be destroyed: true when the actor has sensor
/// attack information with the 0x1000 attack type or the 0xc55b3d2f tag, or when
/// `getChemicalStuff()->byte[0xb8] & 2` is set.
/// The body (0x71005e2b48) has not been decompiled yet; only its signature is known.
bool canBreakRemoteBomb(ksys::act::Actor* actor);

/// Sets the actor's sandstorm, awareness and alert flags to @a in_sandstorm, @a aware and
/// @a alert respectively. The body (0x7100500b50) has not been decompiled yet; only its signature
/// is known.
void setThreeActorFlagBits(ksys::act::ai::ActionBase* ai, bool in_sandstorm, bool aware,
                           bool alert);

/// If a player body hit of @a ai's actor is charging, writes the angle to it to @a out_angle.
/// Returns whether such a body hit was found.
bool getAngleToChargingPlayerBodyHit(DomesticNormal* ai, f32* out_angle);

/// Moves @a out_pos to the ground hit by a ray cast @a dist ahead of @a ai's actor (along its
/// front direction), going from one unit above to eight units below the actor's up axis.
void getGroundPosAheadOfActor(CliffStopEnemyNormal* ai, sead::Vector3f* out_pos, f32 dist);

/// Registers @a ai's dragon with the Dragon Challenge manager when it is created.
void registerDragonToChallengeMgr(DragonFireRoot* ai);

/// Updates the Dragon Challenge xlink effects and state flags for @a ai's dragon.
/// The body (0x7100367fe4) has not been decompiled yet; only its signature is known.
void updateDragonChallengeEffects(DragonFireRoot* ai);

/// Updates the charge animation and the XLink effects of a chemical weapon.
void updateWeaponChemicalEnergyAS(ChemicalWeaponRoot* ai);

/// Searches for an awareness source near @a actor within @a dist, in a cone of @a angle opening
/// at @a speed, and returns its link. Sources whose actor is attached to a calc parent (actor
/// flag 2, bit 0x1e) or is in water are always skipped; when @a require_not_ignited is set,
/// sources whose actor's chemical element is ignited (element state 4) are skipped as well.
ksys::act::BaseProcLink* findNearbyAwareTarget(f32 dist, f32 speed, f32 angle,
                                               ksys::act::Actor* actor, bool require_not_ignited);

/// Writes the target actor's link, transformation and position to @a target.
void setTargetFromActorLink(TargetInfo* target, ksys::act::BaseProcLink* link);

/// Writes the awareness source's link, transformation and last seen position to @a target.
void initNoticeTargetFromAwarenessInstance(TargetInfo* target, ksys::act::AwarenessSource* source);

/// Updates the Dragon Challenge "passing" flag from the distance between @a ai's dragon and the
/// challenge's dungeon.
void updateDragonChallengePassingFlag(DragonFireRoot* ai);

/// Returns the actor linked to the "DragonFireEffectHolder" placement object of @a ai's dragon,
/// or nullptr if there is none.
ksys::act::Actor* getDragonFireEffectHolderActor(DragonFireRoot* ai);

/// Acquires the actors whose creation has finished into their links.
void acquireReadyProcHandlesToLinks(sead::Buffer<ProcHandleLink>* handles);

/// Updates the nav goal of @a ai to a position near its enemy target.
bool updateNavGoalNearEnemyTarget(EnemyMoveToGround* ai);

/// Writes the position of a nav mesh point near @a pos to @a out and returns whether one was
/// found. The body (0x71005e11ac) has not been decompiled yet; only its signature is known.
bool findNavMeshPointNearPos(sead::Vector3f* out, ksys::act::Actor* actor,
                             const sead::Vector3f& pos, f32 search_radius, f32 area_threshold);

/// Writes the link of the weapon held in @a ai's weapon slot to @a out and returns whether a
/// usable weapon was found.
bool getAvailableEnemyWeaponLink(EnemyNoiseTarget* ai, ksys::act::BaseProcLink* out);

/// Finds an unheld shield near @a ai and stores its link on the AI, returning whether one was
/// found.
bool findNearbyUnheldShield(EnemyNoiseTarget* ai);

/// Switches @a ai to hiding or to turning towards its reserved hide position.
void changeToHideOrTurnTowardsHidePos(EnemyHide* ai);

/// Requests creation of the actor equipped in the given slot of @a ai.
void requestCreateEquippedActor(EnemyRecognizeTarget* ai, const sead::Vector3f& pos,
                                const sead::Vector3f& dir);

/// Switches @a ai to the "連絡" (contact) child and marks the enemy target as discovered.
void changeToContactState(EnemyRecognizeTargetBase* ai);

/// Switches @a ai to the "発見" (discover) child and marks the enemy target as discovered.
void changeToDiscoverState(EnemyRecognizeTargetBase* ai);

/// Writes the world position of the bone @a actor's look-at control is bound to into @a out.
/// The body (0x71005db4b8) has not been decompiled yet; only its signature is known.
void getActorBonePos(sead::Vector3f* out, ksys::act::Actor* actor);

/// Returns the total left/right offset angle of @a actor's bone control.
/// The body (0x71005db4dc) has not been decompiled yet; only its signature is known.
f32 getBoneControlTotalOffsetAngleLRMaybe(ksys::act::Actor* actor);

/// Clears the look-at angles of @a actor's bone control.
/// The body (0x71005db498) has not been decompiled yet; only its signature is known.
void clearBoneControlLookAnglesMaybe(ksys::act::Actor* actor);

/// Sets the left/right and up/down look-at angles of @a actor's bone control.
/// The body (0x71005db44c) has not been decompiled yet; only its signature is known.
void setBoneControlLookAnglesMaybe(ksys::act::Actor* actor, f32 angle_lr, f32 angle_ud);

/// Sets the offset that @a actor's bone control adds to the neck's look-at target.
/// The body (0x71005db594) has not been decompiled yet; only its signature is known.
void setBoneControlNeckTargetOffset(ksys::act::Actor* actor, const sead::Vector3f& offset);

/// Turns @a cc towards @a dir, blending with @a actor's current velocity by @a ratio.
/// The body (0x71005e2540) has not been decompiled yet; only its signature is known.
void turnCharacterControllerTowardDir(ksys::phys::CharacterController* cc, ksys::act::Actor* actor,
                                      const sead::Vector3f* dir, f32 ratio);

/// Computes the velocity needed to jump from @a actor's position to @a target_pos under a gravity
/// of @a gravity (in distance per frame squared) for a jump that reaches @a jump_height. The
/// velocity is written to @a out_velocity (without a vertical component) and the number of frames
/// the jump takes is written to @a out_time when it is not null. Returns whether the jump could
/// be calculated.
/// The body (0x71005df66c) has not been decompiled yet; only its signature is known.
bool calcJumpVelocityToPos(sead::Vector3f* out_velocity, ksys::act::Actor* actor,
                           const sead::Vector3f* target_pos, f32* out_time, f32 jump_height,
                           f32 gravity);

/// Returns whether the actor referenced by @a accessor has an attack rigid body with attack info.
/// The body (0x71005e2ad4) has not been decompiled yet; only its signature is known.
bool linkHasAtkWithAttackInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Returns the weapon equipped in the weapon slot @a index of @a actor, or null if the slot is
/// empty or does not hold a usable weapon.
/// The body (0x71005da374) has not been decompiled yet; only its signature is known.
ksys::act::WeaponBase* getEquippedWeaponChecked(ksys::act::Actor* actor, s32 index);

/// Makes @a actor or, if it is not an actor that can hold weapons, the NPC it belongs to, drop
/// the weapon in slot @a index. @a pos is the position the weapon is dropped at relative to the
/// actor; the remaining arguments are forwarded to the actor's dropWeapon, and are named after
/// the matching arguments of WeaponBase::requestDropAtPos.
/// The body (0x71005d85c8) has not been decompiled yet; only its signature is known.
bool combatActorDropWeapon(ksys::act::Actor* actor, const sead::Vector3f* pos, s32 index,
                           bool spins, bool from_hand, void* drop_params, bool flag);

/// Notifies the linked player when an enemy goes down (0x71005d7014).
void notifyLinkedPlayerOfEnemyDownMaybe(ksys::act::Actor* actor);

/// Disables all attention clients, then enables LockOn and AutoAim (0x71005dd2e8).
void enableOnlyLockOnAndAutoAimAttClients(ksys::act::Actor* actor);

/// Enables or disables the chemical power of @a actor, resetting its voltage when disabling.
/// The body (0x71005dd34c) has not been decompiled yet; only its signature is known.
void setChemicalPowerEnabledAndResetVoltage(ksys::act::Actor* actor, bool enabled);

}  // namespace uking::ai

/// Returns whether the point @a pos is visible from the current look-at camera within @a radius.
/// The body (0x7100d8c594) has not been decompiled yet; only its signature is known.
bool visibilityCheckMaybe(const sead::Vector3f& pos, f32 radius);

/// Iterates over the linked placement objects of @a actor and returns the next one that has an
/// actor matching @a filter, updating @a index to resume the search from. @a ai is unused by the
/// original implementation. Returns nullptr once every object has been visited.
/// The body (0x710056be7c) has not been decompiled yet; only its signature is known.
ksys::map::Object*
findNextLinkedPreActor(ksys::act::ai::ActionBase* ai, ksys::act::Actor* actor, s32* index,
                       const sead::IDelegate1R<ksys::act::BaseProcAccessor&, bool>* filter);
