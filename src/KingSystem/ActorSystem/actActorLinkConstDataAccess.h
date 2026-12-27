#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcAccessor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
struct MesTransceiverId;
}  // namespace ksys

namespace ksys::map {
class Object;
class ObjectLinkData;
}  // namespace ksys::map

namespace uking::act {
class WakeBoardPhysics;
}  // namespace uking::act

namespace ksys::res {
class GParamList;
class Shop;
}  // namespace ksys::res

namespace ksys::phys {
class SystemGroupHandler;
class StaticCompoundRigidBodyGroup;
}  // namespace ksys::phys

namespace ksys::act {

class Actor;
class Struct20Base;
struct AttCheckArg;

/// Provides read-only access to actor data for safe, multi-threaded access.
class ActorLinkConstDataAccess : public BaseProcAccessor {
public:
    ActorLinkConstDataAccess() = default;
    explicit ActorLinkConstDataAccess(BaseProc* proc) : BaseProcAccessor(proc) {}

    bool acquireActor(const BaseProcAccessor& other);

    bool hasProc() const { return BaseProcAccessor::hasProc(); }

    /// Returns the acquired BaseProc, or null if there is none.
    BaseProc* getProc() const { return mProc; }

    /// Checks whether the acquired actor is the same as the one accessed by `other`.
    bool hasProc(const ActorLinkConstDataAccess& other) const { return mProc == other.mProc; }

    /// Checks whether the acquired BaseProc is `proc`.
    bool hasProc(BaseProc* proc) const;

    /// Checks whether the acquired BaseProc and the BaseProcLink's actor are the same
    /// by comparing the IDs.
    bool hasProc(const BaseProcLink& link) const;

    template <typename T>
    bool isDerivedFrom() const {
        return sead::IsDerivedFrom<T>(mProc);
    }

    const MesTransceiverId* getMessageTransceiverId() const;
    const sead::Matrix34f& getActorMtx();

    /// Writes the transform of the accessed actor's main rigid body to @a out, or the actor's
    /// matrix if it has no main body, and returns whether a rigid body transform was used.
    bool getRigidBodyMtx(sead::Matrix34f* out) const;

    /// Writes the transform of the rigid body named @a body_name to @a out, or the actor's
    /// matrix if there is no such body. Returns whether a rigid body transform was used.
    bool getRigidBodyMtx(sead::Matrix34f* out, const sead::SafeString& body_name) const;
    /// Returns the extra reach the accessed actor's chemical contributes to its attacks.
    f32 getChemicalReachMaybe() const;
    const sead::BoundBox3f& getAabb();

    bool linkAcquire(BaseProcLink* link) const;
    bool linkAcquireImmediately(BaseProcLink* link) const;

    void debugLog(s32, const sead::SafeString& method_name) const;

    bool isPlayerProfile() const;
    bool isWeaponProfile() const;
    bool isNPCProfile() const;
    bool isEnemyProfile() const;

    /// Returns whether the accessed actor has the third chemical state flag set.
    bool isChemicalStateFlag3Set() const;

    /// Returns the element state of the accessed actor's chemical when @a index is negative, or
    /// of its chemical object with the given @a index otherwise; 0 if there is none.
    /// The body (0x7100d131d0) has not been decompiled yet; only its signature is known.
    s32 getChemicalElementState(s32 index) const;

    /// Returns whether the accessed actor's chemical is currently in element state 2.
    /// The body (0x7100d13448) has not been decompiled yet; only its signature is known.
    bool isChemicalStateTwoMaybe(s32 index) const;

    /// Returns whether the accessed actor's magnet component is currently grabbing something.
    /// The body (0x7100d13bb8) has not been decompiled yet; only its signature is known.
    bool isMagneGrabbed() const;

    /// Returns whether the accessed actor's magnet component reports the player standing on it.
    /// The body (0x7100d13d10) has not been decompiled yet; only its signature is known.
    bool isPlayerStandingOnActorMaybe() const;

    /// Returns whether the accessed actor's character controller is in its "Swimming" form.
    /// The body (0x7100d13dbc) has not been decompiled yet; only its signature is known.
    bool isSwimming() const;

    /// Returns whether the accessed actor's water flag (0x68f) is set.
    /// The body (0x7100d0ff48) has not been decompiled yet; only its signature is known.
    bool isInWater() const;

    /// Returns whether the accessed actor's "stop from stop timer" flag is set.
    /// The body (0x7100d10fb8) has not been decompiled yet; only its signature is known.
    bool isStopFromStopTimer() const;

    xlink::ActorEffects* getXLink() const;

    const sead::SafeString& getProfile() const;
    const sead::SafeString& getName() const;

    const sead::SafeString& getLiftType() const;
    bool isDisableFreezeLift() const;
    bool isDisableBurnLift() const;

    bool hasTag(const char* tag) const;
    bool hasTag(u32 tag) const;
    const char* getUniqueName() const;
    u32 getId() const;
    bool acquireConnectedCalcParent(BaseProcAccessor* accessor) const;
    bool acquireConnectedCalcChild(BaseProcAccessor* accessor) const;
    bool hasConnectedCalcParent() const;
    /// Returns whether the accessed actor is hidden by a demo "visible off" action.
    bool isHiddenByDemo() const;

    bool deleteLater(BaseProc::DeleteReason reason) const;
    bool deleteEx(BaseProc::DeleteReason reason) const;
    /// Sets the accessed actor's DieInfo state to @a die_state and deletes it with a fade-out.
    /// The body (0x7100d0eaa4) has not been decompiled yet; only its signature is known.
    bool deleteExFadeOut(s32 die_state) const;
    bool sleep(BaseProc::SleepWakeReason reason) const;
    bool wakeUp(BaseProc::SleepWakeReason reason) const;
    bool setProperties(int x, const sead::Matrix34f& mtx, const sead::Vector3f* vel,
                       const sead::Vector3f* ang_vel, const sead::Vector3f* scale,
                       bool is_life_infinite, int i, int life) const;
    bool setProperties(const sead::Matrix34f& mtx, const sead::Vector3f* vel,
                       const sead::Vector3f* ang_vel, const sead::Vector3f* scale,
                       bool is_life_infinite, int i, int life) const;
    bool setMtx(const sead::Matrix34f& mtx) const;
    bool isStateSleep() const;
    bool isStateCalc() const;
    /// Returns whether the accessed actor's awareness source is disabled, i.e. whether the
    /// actor has been hidden from the awareness system by actions such as SystemHide.
    /// The body (0x7100d13e9c) has not been decompiled yet; only its signature is known.
    bool isAwarenessSourceDisabled() const;

    bool isDeletedOrDeleting() const;
    bool isDeleted() const;

    /// Applies an extra move vector to the accessed actor's root AI, if it has one.
    void applyExtraMoveVec(const sead::Vector3f& vec, const sead::Vector3f& pos, f32 scale) const;

    /// Returns the acquired actor's current life, or 0 if there is no actor.
    s32 actorGetLife() const;

    /// Returns the acquired actor's max life, or 0 if there is no actor.
    s32 actorGetMaxLife() const;

    res::GParamList* getGParamList() const;
    res::Shop* getShopData() const;
    uking::act::Rideable* getRideable() const;
    /// Returns the mount's nav mesh character when available, otherwise the actor's (0x7100d0f57c).
    phys::NavMeshCharacter* getNavMeshCharacter() const;

    /// Returns the gear the accessed rideable is currently in: the requested gear while a gear
    /// change is pending, otherwise the gear that is playing. Returns 0 when there is no rideable.
    /// The body (0x7100d1443c) has not been decompiled yet; only its signature is known.
    s32 getRideGearMaybe() const;

    /// Returns the animal type of the accessed rideable (e.g. 11 for the motorcycle), or 1 if it
    /// has no rideable animal type.
    /// The body (0x7100d14598) has not been decompiled yet; only its signature is known.
    s32 getRiddenAnimalTypeMaybe() const;

    const sead::SafeString& getAttackSpHitActor() const;
    const sead::SafeString& getAttackSpHitTag() const;
    const sead::SafeString& getAttackWeakHitTag() const;
    f32 getAttackSpHitRatio() const;
    s32 getAttackPower() const;

    bool checkLinkTagActivated(bool a, bool b);
    void triggerLink();
    map::ObjectLinkData* getMapObjectLinkData() const;
    map::Object* getMapObject() const;

    s32 getEnemyRank() const;

    bool getSameGroupActorName(sead::SafeString* name) const;

    /// Returns whether the accessed actor is a stasis (time-freeze) target.
    bool isStasisTarget() const;
    bool isPlayerTheConnectedParent() const;

    /// 0x7100d10e6c: returns whether bit `bit` is set in the accessed actor's flags2.
    bool checkFlag2(u32 bit) const;

    /// 0x7100d10f0c: returns whether the accessed actor is registered with the map.
    bool isRegistered() const;

    const sead::Vector3f& getPreviousPos() const;

    void setThisActorAsParent(BaseProc* child, bool delete_parent_on_delete);
    void setThisActorAsChild(BaseProc* parent, bool delete_child_on_delete);

    bool isAttClientEnabled(const sead::SafeString& client) const;

    /// Runs the attention client named @a client and returns whether the check matched.
    /// `isPlayer` selects the player-specific behaviour of the check (0x7100d13ae4).
    bool checkAttClient(const sead::SafeString& client, Actor* actor, const AttCheckArg& arg,
                        bool isPlayer) const;

    bool isFlyingBalloon() const;
    u32 getBalloonHungActorBaseProcID() const;

    /// Notifies `actor` that the accessed proc has been linked to it, if it accepts such a link.
    void notifyParentActorMaybe(Actor* actor);

    /// Finds the accessed actor's "connect rope" rigid body and stores it on `physics`.
    void acquireConnectRopeBodyMaybe(uking::act::WakeBoardPhysics* physics) const;

    /// Combines @a info into the damage info the accessed actor's damage manager has collected, so
    /// that the manager takes it into account on its next damage calculation.
    /// The body (0x7100d14ea4) has not been decompiled yet; only its signature is known.
    void combineDamageInfo(Struct20Base* info) const;

    /// Returns the accessed actor, or nullptr if the accessed proc is not an actor.
    Actor* getActor() const { return static_cast<Actor*>(getProcIfActor(mProc)); }

    /// Returns whether the accessed actor is currently inside a carry box.
    bool isInCarryBox() const;

    f32 getHorseMoveRadius() const;
    f32 getHorseAvoidOffset() const;
    bool horseTargetedIsCircularMoveAlways() const;

    /// Returns the gear (speed level) of the rideable the accessed actor is riding, or 0.
    s32 getGear() const;

private:
    static BaseProc* getProcIfActor(BaseProc* proc) {
        if (proc && sead::IsDerivedFrom<Actor>(proc))
            return proc;
        return nullptr;
    }

    u8 _10 = 0;
};
KSYS_CHECK_SIZE_NX150(ActorLinkConstDataAccess, 0x18);

inline bool acquireActor(BaseProcLink* link, ActorLinkConstDataAccess* accessor) {
    return link->getProcInContext([accessor](BaseProc* proc, bool valid) {
        if (!proc) {
            if (!valid)
                accessor->acquire(nullptr);
            return false;
        }
        return accessor->acquire(sead::DynamicCast<Actor>(proc));
    });
}

/// Returns whether the linked actor is currently riding a mount.
/// The body (at 0x7100d12e64) has not been decompiled yet; only its signature is known.
bool isRidingActor(const ActorLinkConstDataAccess* accessor);

/// Checks whether the proc acquired through the accessor has the "do not delete" flag set.
bool hasDoNotDeleteFlag(ActorLinkConstDataAccess* accessor);

/// Acquires the actor that the given actor links to under the link name `key` into `accessor`.
/// The body (at 0x7100ee2260) has not been decompiled yet; only its signature is known.
void findLinkedActor(BaseProcAccessor* accessor, Actor* actor, const sead::SafeString& key);

/// Finds the map object referenced by an actor's link data, matching @a name and
/// @a unique_name. If @a out_index is not null, the index of the matching reference is
/// written to it.
ksys::map::Object* findLinkReferenceObj(BaseProc* proc, const sead::SafeString& name,
                                        const sead::SafeString& unique_name, s32* out_index);

/// Finds the map object referenced by an actor's link data, matching @a name and
/// @a unique_name. The actor's proc link is resolved through the event system, and the dummy
/// proc link is used if the actor is not part of an event.
ksys::map::Object* findLinkReferenceObj(Actor* actor, const sead::SafeString& name,
                                        const sead::SafeString& unique_name);

/// Acquires the proc referenced by @a link and finds the map object in its link data that
/// matches @a name and @a unique_name. The body (at 0x7100ee25f0) has not been decompiled yet;
/// only its signature is known.
ksys::map::Object* findLinkReferenceObj(BaseProcLink* link, const sead::SafeString& name,
                                        const sead::SafeString& unique_name, s32* out_index);

/// Returns @a actor's proc link in the active event, or the dummy proc link if there is none.
BaseProcLink* getBaseProcLinkForActorOrDummy(Actor* actor);

/// Acquires the actor that `actor` is linked to through the placement link with the given
/// `name`. If no such actor exists, `accessor` is reset.
bool findLinkedActor(ActorLinkConstDataAccess* accessor, Actor* actor,
                     const sead::SafeString& name);

/// Acquires the actor that `actor` is linked to through its sensor-bind placement link into
/// `accessor`. If there is no such link the accessor is reset.
bool acquireSensorBindActor(ActorLinkConstDataAccess* accessor, Actor* actor);

/// Acquires the ForSale placement link target, or resets the accessor (0x7100ee2800).
bool acquireForSaleLinkTarget(ActorLinkConstDataAccess* accessor, Actor* actor);

namespace acc {
/// Tests the actor's special job type override mask (0x7100d0efa4).
bool hasSpecialJobTypeOverride(const ActorLinkConstDataAccess& accessor, JobType type);

/// Returns the system group handler of the layer @a layer for the accessed actor, or null if
/// there is none.
ksys::phys::SystemGroupHandler* getSystemGroupHandler(const ActorLinkConstDataAccess& accessor,
                                                      u32 layer);

/// Finds the map object referenced by the accessed actor's placement links, matching @a name
/// and @a unique_name. This is the accessor-taking implementation of findLinkReferenceObj.
ksys::map::Object* findLinkReferenceObj(const ActorLinkConstDataAccess& accessor,
                                        const sead::SafeString& name,
                                        const sead::SafeString& unique_name, s32* out_index);

/// Returns whether the nav mesh of @a actor can reach the actor referenced by @a accessor.
/// @a moving_dist is the maximum horizontal distance allowed when the target is moving and
/// @a resting_dist the one allowed when it is at rest; negative values skip the distance check.
/// The body (0x7100d123a0) has not been decompiled yet; only its signature is known.
bool canReachTargetOnNavMesh(const ActorLinkConstDataAccess& accessor, f32 moving_dist,
                             f32 resting_dist, Actor* actor);

/// Returns the accessed actor's velocity, or the zero vector if there is no actor.
const sead::Vector3f& getVelocity(const ActorLinkConstDataAccess& accessor);

/// Returns the accessed actor's angular velocity, or the zero vector if there is no actor.
const sead::Vector3f& getAngularVelocity(const ActorLinkConstDataAccess& accessor);

/// Writes the accessed actor's gravity to @a out. Returns whether the actor was available.
bool getGravity(const ActorLinkConstDataAccess& accessor, sead::Vector3f* out);

/// Returns the accessed actor's field at 0x454, or the zero vector if there is no actor.
const sead::Vector3f& getField44C_Vec3(const ActorLinkConstDataAccess& accessor);

/// Returns the accessed actor's field at 0x460, or the zero vector if there is no actor.
const sead::Vector3f& getField458_Vec3(const ActorLinkConstDataAccess& accessor);

/// Returns the accessed actor's field at 0x448, or the zero vector if there is no actor.
/// The body (0x7100d108d0) has not been decompiled yet; only its signature is known.
const sead::Vector3f& getField440_Vec3(const ActorLinkConstDataAccess& accessor);

/// Returns the accessed actor's field at 0x490, or 0 if there is no actor.
/// The body (0x7100d10a08) has not been decompiled yet; only its signature is known.
f32 getField488(const ActorLinkConstDataAccess& accessor);

/// Returns the accessed actor's position from two frames ago.
const sead::Vector3f& getPreviousPos2(const ActorLinkConstDataAccess& accessor);

/// Writes the accessed actor's home matrix to `out`.
void getHomeMtx(const ActorLinkConstDataAccess& accessor, sead::Matrix34f* out);

/// Writes the accessed actor's home matrix to `out` without applying the transform of its
/// static compound body group (unlike getHomeMtx).
void getHomePos(const ActorLinkConstDataAccess& accessor, sead::Matrix34f* out);

/// Returns the accessed actor's field body group.
phys::StaticCompoundRigidBodyGroup* const&
getFieldBodyGroup(const ActorLinkConstDataAccess& accessor);

/// Writes the accessed actor's matrix (through its connected calc parents) to `out`.
/// Returns whether an actor matrix could be read.
bool getMtx(const ActorLinkConstDataAccess& accessor, sead::Matrix34f* out);

/// Writes the translation of the accessed actor's matrix (through its connected calc parents) to
/// `out`. The body (0x7100d114a4) has not been decompiled yet; only its signature is known.
void getMtxPos(const ActorLinkConstDataAccess& accessor, sead::Vector3f* out);

/// Acquires the actor that holds the weapon accessed by `accessor` into `out`.
/// Returns whether an actor could be acquired.
bool acquireParentActor(ActorLinkConstDataAccess& accessor, ActorLinkConstDataAccess* out);

/// Returns the chemical element index that corresponds to the rigid body named `name`,
/// or -1 if there is none.
s32 getChemicalElementIndex(const ActorLinkConstDataAccess& accessor, const sead::SafeString& name);

/// Writes the two corners of the accessed actor's AABB to @a out_a and @a out_b.
/// Returns whether a bounding box could be read.
bool getAabb(const ActorLinkConstDataAccess& accessor, sead::Vector3f* out_a,
             sead::Vector3f* out_b);

/// Returns the rideable actor (e.g. a horse) accessed by @a accessor, or null if there is none.
uking::act::Rideable* getHorseOptions(const ActorLinkConstDataAccess& accessor);

/// Returns the ride link of the rideable actor accessed by @a accessor, or null if there is none.
uking::act::Rideable::ProcLink* getHorseRideStuff(const ActorLinkConstDataAccess& accessor);

/// Returns the accessed actor's position two frames ago.
const sead::Vector3f* getPosition2(const ActorLinkConstDataAccess& accessor);

/// Helpers for rope actors that expose a "hung point" (the point the rope hangs from).
namespace x {
/// Returns whether the hung point of the rope accessed by @a accessor has been cut off.
bool isHungPointCutOff(const ActorLinkConstDataAccess& accessor);

/// Requests a cut at the first (0) or last (1) end of the accessed rope.
void requestCutOffHungPoint(const ActorLinkConstDataAccess& accessor, s32 end);

/// Returns the position of the hung point of the rope accessed by @a accessor. @a ratio selects
/// the point along the rope and is clamped to [0, 1].
sead::Vector3f getHungPointPos(const ActorLinkConstDataAccess& accessor, f32 ratio);
}  // namespace x
}  // namespace acc

}  // namespace ksys::act
