#pragma once

#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <gsys/gsysModel.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <xlink2/xlink2Handle.h>
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/ActorSystem/actActorEditorNode.h"
#include "KingSystem/ActorSystem/actActorInitArg.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actPhysicsConstraints.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Map/mapMubinIter.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Resource/resModelResourceTextureCache.h"
#include "KingSystem/Resource/resModelTextureBinding.h"
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/AtomicLongBitFlag.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"

namespace uking::act {
class DropData;
class FootRotationRideInfo;
class HeldState;
class IPlayer;
class Rideable;
}  // namespace uking::act

namespace uking {
class AutoPlacementMgr;
class MagneComponent;
class StasisMgr;
}  // namespace uking

namespace gsys {
class Model;
}  // namespace gsys

namespace ksys {

namespace as {
class ASList;
class IntSelector;
}  // namespace as

namespace map {
class Object;
class Rail;
}  // namespace map

namespace mii {
class HylianInfo;
class UMii;
}  // namespace mii

namespace phys {
class StaticCompoundRigidBodyGroup;
class InstanceSet;
class Reaction;
class RagdollInstance;
class RigidBody;
class RigidBodySet;
class CharacterController;
class NavMeshCharacter;
enum class MotionType;
}  // namespace phys

namespace reaction {
class ContactReactionUnit;
}  // namespace reaction

namespace world {
class ActorWorldInfo;
}  // namespace world

namespace chm {
class Object;
}  // namespace chm

namespace res {
class Handle;
}  // namespace res

namespace xlink {
class ActorEffects;
}  // namespace xlink

namespace evt {
class Event;
}  // namespace evt

namespace act {

namespace ai {
class RootAi;
}

class LifeRecoverInfo;
class Actor;
class ActorCreator;
class ActorBoneControl;
class ActorParts;
class ActorLinkConstDataAccess;
class ActorParam;
class Attention;
class ActorAttention;
class ActorContactCollector;
class AwarenessInstance;
class AwarenessSourceHolder;
class ActorWeapons;
class BaseProcLink;
class BoneControl;
class BoneHandleBase;
class Chemical;
class ImpulseBaseProcLink;
class IDamageManager;
class LodState;
class ActorBind;
class PlayerArmors;
class Schedule;
struct DieInfo;

// FIXME: move this to a separate file and rename
/// Callback object that the actor registers with its model (the model keeps a pointer to it next
/// to the animation). Its hooks are the ones gsys::Model calls around applying the animation,
/// updating the world matrices and clearing the material parameter overrides.
class UMiiModelLink {
public:
    explicit UMiiModelLink(Actor* actor) : mActor(actor) {}

    /// Called right before the model's animation is applied to it (before
    /// ModelAnimation::applySkeletalAnm and ModelAnimation::applyMaterialAnm). Empty here; no
    /// override is known.
    virtual void preApplyAnimation(gsys::Model* model) {}
    /// Called right before the world matrices of the model units are updated (before the
    /// updateWorldMatrixModelUnit_ loop). Empty here; no override is known.
    virtual void preUpdateBoneMatrices(gsys::Model* model) {}
    /// Called right after the world matrices of the model units were updated. Empty here; the
    /// model callback of uking::ai::FishRoot overrides it to update the bone matrices of the
    /// model from its own data.
    virtual void updateBoneMatrices(gsys::Model* model) {}
    /// Called after the material parameter overrides of the model were cleared. The original
    /// implementation (a real out-of-line function) applies the actor's Mii model to @a model
    /// through ksys::mii::ModelCreator, using Actor::mUMii and Actor::mUMiiHylianInfo, and sets
    /// bit 0x400000 in Actor::mActorFlags2; declare it without a body.
    virtual void onMaterialParameterCleared(gsys::Model* model);

private:
    Actor* mActor = nullptr;
};
KSYS_CHECK_SIZE_NX150(UMiiModelLink, 0x10);

struct ActorUniqueName {
    sead::BufferedSafeString* unique_name;
    sead::FixedSafeString<16> change_attention_type;
};
KSYS_CHECK_SIZE_NX150(ActorUniqueName, 0x30);

class Actor : public BaseProc, public ActorMessageTransceiver::IHandler {
public:
    enum class StasisFlag {
        _1 = 1,
        _2 = 2,
        _4 = 4,
    };

    enum class ActorFlag {
        /// Set while the actor's model bind info is locked and may no longer be changed.
        IsModelBindInfoLocked = 0x5,
        /// Set on actors that have been marked as a target of the stasis rune.
        IsStasisTarget = 0x9,
        /// Set while the actor is alive (see isAlive()).
        IsAlive = 0xa,
        /// Set on actors that other actors can stand on (provisional: inferred from
        /// ObjBoardWoodTriangle01::enter_; no other code reads this bit yet).
        IsStandable = 0x13,
        /// Set while the actor is frozen by the stasis rune.
        IsStasised = 0x18,
        /// Set on actors that the event manager ignores when deciding which actors to keep alive.
        IsExcludedFromEvents = 0x1c,
        /// Set on actors that deleteAllActors has scheduled for deletion on a system reset.
        IsQueuedForResetDeletion = 0x1f,
        /// Set while the actor is reserved (e.g. by the ExplodeReserved action).
        IsReserved = 0x20,
        /// Set on actors that have been deleted and may no longer be used as a target.
        IsDeleted = 0x25,
        IsAutoPlaced = 0x29,
        /// Set on actors that were spawned as part of a nearby auto-placement.
        IsAutoPlacementNear = 0x2a,
        /// Set on weapons that are sheathed (not held in hand).
        IsSheathed = 0x2b,
        /// Set on actors that are currently airborne, e.g. while an ascending current lifts them
        /// (RisingAirOneTime) or while a thrown chemical ball is in flight (DragonChemicalBall).
        IsInAir = 0x2c,
        /// Set while the DisableForbidJob behavior is active.
        JobForbiddingDisabled = 0x2d,
        /// Set on actors whose own message transceiver must not be used;
        /// ActorLinkConstDataAccess::getMessageTransceiverId returns a default id instead.
        IsMessageTransceiverDisabled = 0x2e,
        /// Set on actors whose behaviour is driven by an animal timeline.
        UsesAnimalTimeline = 0x33,
        /// Set by NPC movement while a door is nearby, even before it can be opened.
        IsNearDoor = 0x34,
        UseOcclusionQuery = 0x39,
        /// Set while the actor must keep an upright standing posture (KeepStandingPosture).
        KeepStandingPosture = 0x3a,
        /// Set from the "@W" instance parameter; the actor's wake-up state then follows the
        /// actor it was created from.
        Wait = 0x6,
        /// Set once the event launched from an EventTagRootAI has actually started.
        IsEventStarted = 0x3c,
        /// Set when an EventTagRootAI's event could not be started.
        IsEventStartFailed = 0x3d,
    };

    enum class ActorFlag2 : u32 {
        /// Set while the actor is being deleted; such actors may no longer be drawn or used.
        IsDeleted = 1 << 0,
        InstEvent = 0x8,
        /// Set while the actor's transform is driven by an animation.
        IsAnimDrivenTransform = 0x10,
        Invisible = 0x20,
        NoDistanceCheck = 0x80,
        /// Set on actors whose transformation is driven by the player (e.g. held equipment).
        PlayerControl = 0x200,
        /// Set on actors that the actor system must not delete on its own (for example because an
        /// AI action keeps a link to them; "IsNoSystemDelete" on the creating actor).
        IsNoSystemDelete = 0x2000,
        /// Set once the actor is dead (life reached zero).
        IsDead = 0x8000,
        /// Set while the actor is on guard (e.g. an enemy investigating a sound) but has not
        /// fully noticed the target yet.
        IsAlert = 0x1000000,
        /// Set once the actor has fully noticed the target.
        IsAware = 0x2000000,
        Alive = 0x4000000,
        /// Set on actors while a sandstorm makes them emit the force-escape signal to nearby prey.
        IsInSandstorm = 0x8000000,
        /// Set while the player, who is the actor's enemy target, is performing a large (spin)
        /// attack, so that the actor should just-guard it.
        IsPlayerLargeAttackJustGuard = 0x10000000,
        /// Set on actors that are attached to a parent actor through the connected calc parent.
        HasConnectedCalcParent = 0x40000000,
        /// Set on an actor while it is attached to (for example hanging from) another actor.
        IsAttachedMaybe = 0x4000,
        /// Set on actors that are managed by the gear (cog wheel) system.
        IsGearMgrTarget = 0x40,
        /// Set on Octarocks while their wig is reacting (e.g. after being cut).
        IsWigReaction = 0x80000000,
    };

    enum class DeleteType {
        /// The ordinary delete type, used by ActorLinkConstDataAccess::deleteEx. Unlike the
        /// fade-out variants it does not wake the actor up.
        Normal = 1,
        _2 = 2,
        _3 = 3,
        /// Fades the actor out before deleting it.
        FadeOut = 4,
        /// Fades the actor out and revives it afterwards; inferred from the single NoCountDead use.
        FadeOutAndRevive = 5,
    };

    explicit Actor(const CreateArg& arg);
    ~Actor() override;

    static Actor* construct(const CreateArg& arg, sead::Heap* heap);

    SEAD_RTTI_OVERRIDE(Actor, BaseProc)

public:
    const sead::SafeString& getProfile() const;
    const char* getUniqueName() const;

    /// Returns the name of the bone/node that the weapon in `slot` is held by.
    const sead::SafeString& getGrabSlotNode(s32 slot) const;
    /// Returns the name of the "pod" node that the weapon in `slot` is held by.
    const sead::SafeString& getGrabSlotPodNode(s32 slot) const;

    /// Writes the actor's placement name and unique name to the given strings.
    void getPlacementNameAndUniqueName(sead::BufferedSafeString* placement_name,
                                       sead::BufferedSafeString* unique_name) const;

    ai::RootAi* getRootAi() const { return mRootAi; }
    const ActorParam* getParam() const { return mActorParam; }
    map::Object* getMapObject() const { return mMapObject; }
    const sead::BitFlag16& getDrawDistanceFlags() const { return mDrawDistanceFlags; }
    ActorAttention* getAttention() const { return mAttention; }
    ActorBoneControl* getActorBoneControl() const { return mBoneControl; }
    map::Rail* getRail(s32 index) const;
    map::Rail* getRail(const sead::SafeString& name) const;
    const map::MubinIter& getMapObjIter() const { return mMapObjIter; }
    /// Returns the actor's "FieldBodyGroup" parameter, or -1 if it is not set.
    s32 getFieldBodyGroupId() const;
    /// Returns the actor's static compound rigid body group, or nullptr if there is none.
    phys::StaticCompoundRigidBodyGroup* const& getFieldBodyGroup() const { return mFieldBodyGroup; }
    as::ASList* getASList() const { return mASList; }
    /// Returns the AS list unless it is the dummy list that actors without animations use.
    as::ASList* getASListIfValid() const;
    AwarenessInstance* getAwareness() const { return mAwareness; }
    Schedule* getSchedule() const { return mSchedule; }
    bool isRegisteredVillager() const { return mVillagerListNode.isLinked(); }

    /// Restores the actor's Talk and LockOn attention clients, enabling them when the schedule
    /// allows the NPC to be talked to and disabling them otherwise.
    void updateTalkAndLockOnAttention();

    const sead::Matrix34f& getMtx() const { return mMtx; }
    sead::Matrix34f& getMtx() { return mMtx; }
    gsys::Model* getModel() const { return mModel; }
    /// Writes the world matrix of the bone named @a node_name to @a mtx.
    /// Returns whether the actor's model has a bone with that name.
    bool getBoneWorldMatrix(sead::Matrix34f* mtx, const sead::SafeString& node_name) const;
    const sead::Matrix34f& getHomeMtx() const { return mHomeMtx; }
    void getHomeMtx(sead::Matrix34f* out) const;
    /// Sets the actor's home matrix. Actors that belong to a static compound rigid body group
    /// store the matrix in the group's local space, so @a mtx is converted to it first.
    /// The body (0x71011c8b04) has not been decompiled yet; only its signature is known.
    void setHomeMtx(const sead::Matrix34f& mtx);
    void getHomePos(sead::Vector3f* pos) const;
    /// Fills @a pos with the actor's world position (offset by its local drop offset).
    bool getWorldPos(sead::Vector3f* pos) const;
    /// Returns whether `body` belongs to the actor's physics instance set.
    bool hasPhysicsBody(phys::RigidBody* body) const;
    /// Returns whether the current time of day or weather is in the actor's LifeCondition
    /// resource's "Invalid" lists (0x7100ee1d48).
    bool isInInvalidTimeAndWeather() const;
    /// Returns whether the current time of day or weather is in the actor's LifeCondition
    /// resource's "Delete" lists (0x7100ee1e94).
    bool isInTimeAndWeather() const;
    const sead::Vector3f& getVelocity() const { return mVelocity; }
    /// Returns how deep the actor is in water, or -1 if it is not (fully) submerged.
    f32 getDepthInWater() const;
    const sead::Vector3f& getAngVelocity() const { return mAngVelocity; }
    const sead::Vector3f& getScale() const { return mScale; }
    sead::Vector3f& getScale() { return mScale; }
    const sead::Vector3f& getCenterPos() const { return mCenterPos; }
    const sead::Vector3f& getPreviousPos2() const { return mPreviousPos2; }
    const sead::BoundBox3f& getAabb() const { return mAabb; }
    phys::RigidBody* findPhysicsBodyByName(const char* group, const char* body);
    /// Returns the rigid body set with the given name, or nullptr if there is none.
    phys::RigidBodySet* getRigidBodyByName(const char* name);
    void setMatrix(const sead::Matrix34f& mtx, const sead::Vector3f* scale);
    /// Sets the actor's model matrix from a position, a rotation matrix and an optional scale,
    /// then recomputes the home matrix (0x71011c7020).
    void setMatrix(const sead::Vector3f& pos, const sead::Matrix33f& rot,
                   const sead::Vector3f* scale);
    /// Copies @a mtx to the actor's physics matrix and raises the flag that marks the actor's
    /// transform as updated (0x71011c88c0).
    void setMtxAndFlag(const sead::Matrix34f& mtx);
    /// Synchronizes physics using the current transform and binding (0x71011cb390).
    void syncPhysicsFromMtx();
    /// Marks the matrix of the actor's physics instance set as dirty (0x71011d6c14).
    void actorPhysicsSetFlag2();
    /// Moves the actor to @a pos.
    void setPosition(const sead::Vector3f& pos);
    /// Sets the actor's model matrix (without resetting it through the physics system).
    void setMtx(const sead::Matrix34f& mtx);
    /// Sets the actor's velocity.
    void setVelocity(const sead::Vector3f& velocity);
    /// Sets the motion type of the actor's rigid bodies and character controller.
    /// @a enable_all_contacts selects how the character controller's contacts are handled when
    /// @a motion_type is the keyframed motion type.
    void setMotionType(phys::MotionType motion_type, bool enable_all_contacts);
    /// Sets the actor's velocity and angular velocity.
    /// Nothing is set if the actor is already being calculated. Either argument may be null.
    void setVelocity(const sead::Vector3f* velocity, const sead::Vector3f* ang_vel);
    /// Sets @a index as the index of the actor's root AI, unless the actor is already being
    /// calculated (0x71011c8ba4).
    void setRootAiIndexBeforeCalc(u32 index);
    /// Sets the linear and angular velocity of the actor's main rigid body and character
    /// controller. The body (0x71011dae64) has not been decompiled yet; only its signature is
    /// known.
    void setLinearAndAngularVelocity(const sead::Vector3f& linear, const sead::Vector3f& angular);
    /// Resets the actor's position and rotation (either argument may be null).
    void resetPositionAndRotation(const sead::Vector3f* pos, const sead::Vector3f* rot);
    phys::RigidBody* getMainBody() const { return mMainBody; }
    /// Returns the actor's main rigid body, preferring the body of its character controller when
    /// the actor has one. The body (0x71011d7c18) has not been decompiled yet; only its signature
    /// is known.
    phys::RigidBody* getPhysicsMainBody();
    /// Replaces the actor's main body with @a body and returns the previous main body, or null
    /// if @a body is not part of the actor's physics. The body (0x71011db364) has not been
    /// decompiled yet; only its signature is known.
    phys::RigidBody* setMainBody(phys::RigidBody* body);
    phys::RigidBody* getTgtBody() const { return mTgtBody; }
    /// A pointer that, when set, inhibits the actor's AI and distance-based unloading.
    void* getAiInhibitor() const { return mAiInhibitor; }
    /// Returns the actor's physics ragdoll instance, or null if it has no physics or ragdoll.
    phys::RagdollInstance* getRagdollInstance() const;

    /// Adds the bone handle to this actor's list of bound bone handles.
    void boneHandleStuff(BoneHandleBase* handle, bool is_dynamic);
    /// Removes the bone handle from this actor's list of bound bone handles.
    void unbindBoneHandle(BoneHandleBase* handle);

    void clearFadeInCreate();
    /// Fades the actor's model out and puts the actor to sleep.
    void fadeOutSleep(BaseProc::SleepWakeReason reason);
    /// Emits the effect that plays when the actor disappears.
    /// The body (0x71011d6cbc) has not been decompiled yet; only its signature is known.
    void emitDisappearEffect();

    const MesTransceiverId* getMesTransceiverId() const { return mMsgTransceiver.getId(); }
    ActorMessageTransceiver& getMessageTransceiver() { return mMsgTransceiver; }
    BaseProcLink& getCreateArgBaseProcLink() { return mCreateArgBaseProcLink; }
    void sendMessage(const MesTransceiverId& dest, const MessageType& type, void* user_data,
                     bool ack);
    bool sendMessage(IMessageBroker& broker, const MessageType& type, void* user_data, bool ack);
    bool sendMessageMaybe(const MesTransceiverId& dest, const MessageType& type, void* user_data,
                          bool ack);
    void sendMessageOnProcessingThread(const MesTransceiverId& dest, const MessageType& type,
                                       void* user_data, bool ack);

    /// Emits a message to the actors linked to this actor's placement object.
    void emitMessage(MessageType type, void* user_data);

    f32 getDeleteDistance() const {
        return sead::Mathf::sqrt(sead::Mathf::clampMin(mDeleteDistanceSq, 0.0f));
    }

    f32 getDeleteDistanceSq() const { return mDeleteDistanceSq; }

    void setDeleteDistance(f32 distance) { mDeleteDistanceSq = sead::Mathf::square(distance); }

    phys::CharacterController* getCharacterController();
    /// Enables or disables drawing of this actor's model.
    void setModelDrawEnabled(bool enabled);

    /// Forwards the event join request @a request to the actor's connected actors.
    void forwardEventJoinRequestToConnectedActors(void* request);

    /// Sets the amount of the actor's model effect (used by warp effects).
    void setModelEffectAmount(f32 value);
    /// @return the amount of the actor's model effect (used by warp effects).
    f32 getModelEffectAmount() const { return mModelEffectAmount; }
    /// Returns the actor's physics instance set, or null if it has none.
    phys::InstanceSet* getPhysics() const { return mPhysics; }
    /// Returns the transform that the actor's animation drives, or null if the actor's transform
    /// is not animation-driven.
    sead::Matrix34f* getAnimDrivenTransform() const { return mAnimDrivenTransform; }
    /// Borrows the event actor's root matrix until the actor is restored after the event.
    void setAnimDrivenTransform(sead::Matrix34f* mtx) { mAnimDrivenTransform = mtx; }

    /// Removes the actor's physics from the world. When @a reset_links is set the rigid bodies'
    /// links are reset as well. Returns whether anything was removed.
    /// The body (0x71011d8048) has not been decompiled yet; only its signature is known.
    bool removeFromWorld(bool reset_links);
    /// Adds the "Tgt_Far" rigid bodies and their children to the physics world.
    /// The body (0x7100ee544c) has not been decompiled yet; only its signature is known.
    void addTgtFarBodiesToWorld();
    /// Removes the "Tgt_Far" rigid bodies and their children from the physics world.
    /// The body (0x7100ee5624) has not been decompiled yet; only its signature is known.
    void removeTgtFarBodiesFromWorld();
    /// The contact reaction unit that handles this actor's field reactions, if any.
    reaction::ContactReactionUnit* getContactReactionUnit() const { return mContactReactionUnit; }

    void clearFlag(ActorFlag flag);
    bool checkFlag(ActorFlag flag) const;

    const sead::BitFlag32& getSignals() const { return mSignals; }
    sead::BitFlag32& getSignals() { return mSignals; }

    /// Returns whether the actor is not stable, i.e. whether the "Stable" link signal is off.
    /// The body (0x71011c7990) has not been decompiled yet; only its signature is known.
    bool isNotStable() const;

    /// Attaches the event that this actor belongs to.
    void setEvent(evt::Event* event, void* arg);
    /// Forwards an event leave request to the connected actors.
    void leaveEvent();
    bool isAlive() const;
    void setFlag(ActorFlag flag);
    void setFlag(ActorFlag flag, bool on);

    /// Sets the bits in @a mask in the actor's stasis flags and marks the actor's flags as
    /// having changed.
    /// The body (0x71011d0204) has not been decompiled yet; only its signature is known.
    void setStasisFlags(u32 mask);
    /// Clears the bits in @a mask from the actor's stasis flags and marks the actor's flags as
    /// having changed.
    /// The body (0x71011d0228) has not been decompiled yet; only its signature is known.
    void resetStasisFlags(u32 mask);

    /// Binds `info` to this actor, unless binding has already been locked with
    /// ActorFlag::IsModelBindInfoLocked.
    void setModelBindInfo(ActorBind* info);
    /// Clears the model bind info, unless binding has already been locked with
    /// ActorFlag::IsModelBindInfoLocked.
    void clearModelBindInfo(ActorBind* info);

    bool deleteEx(DeleteType type, DeleteReason reason, bool* ok = nullptr);

    /// Sets the Wait flag if the actor has not finished initialising yet.
    void setWaitFlag();

    /// Reserves an event actor slot for this actor if it does not have one yet.
    void initEventActorSlot();

    /// Requests deletion of the actor and emits the signals / disappear effect that go with it.
    /// @a reason is only used to decide which of those side effects should happen.
    bool deleteAndEmit(DeleteReason reason);
    /// Emits the signals and the disappear effect that go with a deletion request.
    void emitSignalsOrDisappearEffectForDelete(DeleteReason reason);

    /// Called when a delete request fails to go through. Does nothing in the original.
    void failedDelete();

    /// Turns this actor into a pre-actor. @a type selects how the actor is deleted (0 to 3);
    /// @a reason is the delete reason to pass on. Returns whether the actor was removed.
    bool becomePreActor(s32 type, DeleteReason reason);
    /// Returns whether this actor should be reset when deleteAllActors is called.
    bool shouldResetAtSystemReset();

    /// Requests that the actor linked to `accessor` through one of this actor's "Recreate" links
    /// is recreated. Returns whether such a link was found.
    bool requestRecreateLinkedActor(ActorLinkConstDataAccess* accessor);

    /// Links this actor to `actor` so that both are handled as a unit.
    void linkToActor(Actor* actor);

    // The velocity, angular velocity and scale arguments are optional; null pointers leave the
    // corresponding properties unchanged.
    void setProperties(int x, const sead::Matrix34f& mtx, const sead::Vector3f* vel,
                       const sead::Vector3f* ang_vel, const sead::Vector3f* scale,
                       bool is_life_infinite, int i, int life) const;

    void setMtxAndScale(const u32& hash_id, const sead::Matrix34f& mtx, const sead::Vector3f& scale,
                        phys::StaticCompoundRigidBodyGroup* const& body_group);
    bool postCreateInit(const ActorInitArg& arg, sead::Heap* heap, s32 reason);

    // FIXME: figure out return types, parameters and names
    virtual bool canWakeUp_() override;
    /// Called just before the actor is woken up.
    void preWakeUp(BaseProc::SleepWakeReason reason);
    /// Returns the actor's maximum HP.
    virtual s32 getMaxHp();
    /// Returns the actor this actor is attached to, or null if there is none.
    virtual Actor* getAttachedActor();
    /// Forwards the job push to the second-stage job push callback.
    virtual void forwardJobPush();
    virtual bool hasCustomBoundingSphere();
    /// Writes the world-space center and the radius of the actor's bounding sphere.
    virtual void getBoundingSphere(sead::Vector3f* out_center, f32* out_radius) {}
    virtual void releaseImpulseBaseProcLink();
    virtual void setupPhysicsUserTag();
    virtual f32 getGuardableAngle();
    virtual f32 getMass();
    virtual s32 getSubModelNum();
    /// Returns the sub-model at @a index. Actors without sub-models return null.
    virtual gsys::Model* getSubModel(s32 index);
    /// Writes the matrix the actor is positioned with into @a out.
    virtual void getPhysicsMtx(sead::Matrix34f* out);
    /// Called at the end of setMtx with the matrix the actor was just positioned with.
    virtual void onSetMtx(const sead::Matrix34f& mtx) {}
    /// Called when the velocity control state of the actor changed (see
    /// setVelocityControlEnabled). Overridden by RopeBase, which fixes or unfixes its rigid
    /// bodies.
    virtual void onVelocityControlChanged(bool enabled) {}
    virtual void updateNavMeshCharacter(phys::NavMeshCharacter* navmesh);
    /// Returns the actor's nav mesh character, or null if the actor has no physics instance.
    virtual phys::NavMeshCharacter* getNavMeshCharacter();
    virtual phys::RigidBody* getCharacterRigidBody();
    virtual bool isOnGround();
    /// Returns the actor that last attacked this actor, or null if there is none.
    virtual Actor* getAttackerActor();
    virtual bool isAttacking();
    virtual bool isChemicalActive();
    virtual void setChemicalDisabled();
    virtual void getChemicalPos();
    virtual bool isChemicalCulled();
    virtual void deleteAndCreateDropAndEmit(int emit_type);
    virtual bool isDropSpawned();
    /// Writes the actor's body center position to @a out.
    virtual void getBodyCenterPos(sead::Vector3f* out);
    virtual bool isGearMgrTarget();
    virtual void onPreFadeOutDelete();
    virtual void onFadeOutSleep();
    /// Called when one of the actor's fade-out-sleep reasons is cleared while that reason was
    /// still set, i.e. when the fade-out sleep ends. Counterpart of onFadeOutSleep.
    virtual void onFadeOutSleepEnded() {}
    /// Called after a new model opacity was applied to the actor's model. Overridden by
    /// NPC::onModelOpacityApplied and Swarm::onModelOpacityApplied.
    virtual void onModelOpacityApplied(f32) {}
    virtual bool shouldUnload(u32* out_reason);
    virtual void enterCalcSetup();
    virtual void onEnterCalcInit();
    virtual void updateLodStuff();
    /// Hook for the debug UI: re-reads the actor's placement parameters.
    virtual void reloadPlacementParamsForDebug();
    virtual bool isCalcSetupDone();
    /// Starts the actor's model animation after it was woken up.
    virtual void startModelAnimation();
    virtual void preCalc();
    virtual void calc();
    virtual void postCalc();
    virtual void actorHpStuff();
    virtual void postSensorCalc();
    virtual void updateEffects();
    virtual void refreshEffects();
    virtual void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter);
    virtual void postCalcBegin(ksys::VFR::ScopedDeltaSetter* setter);
    virtual void afterModelMatrixUpdate();
    virtual void postCalcEnd();
    virtual bool isPreActor();
    virtual bool handleActorMessage(const Message* message);
    virtual int getCalcTiming();
    virtual bool isCalcActive();
    virtual void updateMtxFromPhysics();
    virtual void setMtx(const sead::Matrix34f& mtx, bool warp, bool update_cloth);
    virtual bool isVisible();
    virtual s32* getLife();
    virtual void updateAttention();
    virtual void updateAttentionInfo();
    virtual void calcAttentionDeep();
    virtual void calcAttentionShallow();
    /// Deletes the actor if it collided with an air wall or a bullet.
    virtual void handleCollisionResponse();
    /// Requests that the notice UI state be set to @a state for at least @a duration seconds.
    virtual void requestNoticeUIState(s32 state, f32 duration);
    /// Returns the notice UI state that is currently applied.
    virtual s32 getNoticeUIState() const;
    virtual s32 selectValue(s32 key, s32 value);
    /// Writes the attention check info used by the attention system.
    virtual void getAttCheckInfo();
    virtual Chemical* getChemicalStuff();
    virtual ActorWeapons* getWeapons();
    Chemical* getChemical() const { return mChemical; }

    world::ActorWorldInfo* getWorldInfo() const { return mWorldInfo; }
    /// Returns the chemical object with the given index, or null if there is no such object.
    chm::Object* getChemicalObject(s32 index);
    /// Read-only access by index (0x71011d8a34).
    const chm::Object* getChemicalObject(s32 index) const;
    /// Returns the chemical object with the given name, or null if there is no such object.
    chm::Object* getChemicalObject(const sead::SafeString& name);
    virtual PlayerArmors* getArmors();
    /// Returns the actor's held (carried) state, or null for actors that cannot be held.
    /// `uking::act::HeldState` is not modelled yet; only the pointer to it is used so far.
    virtual uking::act::HeldState* getHeldState();
    /// Returns the actor's "parts" actor list, or null for actors that have no parts.
    virtual ActorParts* getPartsActorList() { return nullptr; }
    virtual int getExtraHeapSize();
    /// Destroys the models owned by the actor. Swarm is the only class that overrides it, to
    /// destroy the models of its model actors.
    virtual void destroyModels() {}
    int handleMessage(const Message& message) override;
    void handleAck(const MessageAck& ack) override;
    /// Returns the update state that the actor system should put the actor in.
    virtual s32 getUpdateState();
    /// Refreshes the actor's update state so that its calc job is not skipped for the next frames,
    /// and resets the LOD unload timer. Handled messages and AI tag actors call this to keep the
    /// actor updated.
    virtual void refreshState();
    virtual void updateMaterialAnimation();
    virtual s32 getMaterialAnmType();
    virtual void getCameraAlphaHideShallow(f32* alpha, s32* type);
    virtual void getCameraAlphaHideShallowInstant(f32* alpha, s32* type);
    virtual void getCameraAlphaHideDeep(f32* alpha, s32* type);
    virtual void getCameraAlphaHideDeepInstant(f32* alpha, s32* type);
    /// Updates the actor's action script list. Overridden by the enemies, horses, NPCs, the
    /// player and the pause menu player.
    /// @param skip_physics_update  also forwarded, inverted, to the update of the physics
    ///                             instance set and selects the mode of the animation apply
    /// @param update_model         takes the model update path and keeps the actor's
    ///                             "no system delete" flag in sync
    virtual void updateAS(bool skip_physics_update, bool update_model) {
        (void)skip_physics_update;
        (void)update_model;
    }
    /// Overridden by the player and Dragon; adjusts the pose that the animation applies.
    virtual void adjustAnimPose() {}
    /// Updates the actor's action script keys. Overridden by the combat actors and the player.
    virtual void updateASKeys() {}
    virtual void forwardEventJoinRequest(void* request);
    /// Sets or clears the stasis flag and updates the actor's effects accordingly.
    virtual void setStasised(bool stasised);
    /// Returns the actor's inverse kinematics controller, if it has one.
    virtual void* getIkController();
    virtual void startAnimation();
    virtual bool isAnimationFinished();
    virtual void getModelMtx();
    /// Returns the placement state the actor starts in.
    virtual s32 getPlacementState();
    virtual void onPlacementObjReset();
    virtual void getAtk();
    virtual ActorContactCollector* getContactCollector();
    virtual IDamageManager* getDamageMgr();
    virtual uking::MagneComponent* getMagneComponent();
    /// Returns the player interface embedded in player actors, or null for every other actor.
    virtual uking::act::IPlayer* getIPlayer();
    virtual uking::act::FootRotationRideInfo* getRideInfo();
    virtual uking::act::Rideable* getRideable();
    virtual uking::act::Rideable* getRideableUnchecked();
    virtual uking::act::Rideable::ProcLink* getRiderLink();
    virtual uking::act::DropData* getDropData();
    /// Returns the actor's death/disappear state, or null if the actor has none.
    virtual DieInfo* getDieInfo();
    virtual LifeRecoverInfo* getLifeRecoverInfo();
    virtual bool isAwake();
    virtual bool isSleepingMaybe();
    virtual f32 getModelOpacity();
    /// Sets the model opacity scale; marks the model as dirty when it changes.
    void setModelOpacity(f32 opacity);
    /// Sets the model opacity the actor starts fading in from.
    void setStartModelOpacity(f32 opacity) { mStartModelOpacity = opacity; }
    virtual bool isModelReady();
    /// Returns the rigid body the magne system acts on, or null if there is none.
    virtual void getMagneRigidBodyMaybe();
    /// @return whether the actor is held by an enemy actor.
    virtual bool isHeldByEnemy();
    virtual void connectEditorNode();
    virtual void disconnectEditorNode();
    virtual void beforeModelMatrixUpdate();
    /// Advances the actor's bone control and reports whether it succeeded.
    virtual bool calcBoneControl();
    /// Recomputes the links of the actors held by this actor's weapons.
    virtual void fixupLinkedActorArray(sead::Buffer<ksys::act::Actor*>& actors);

    /// Checks whether the actor is far enough away from the player to be unloaded; the unload
    /// reason is written to @a out_reason.
    bool shouldUnloadBecauseOfDistance(u32* out_reason);

    void preDelete1_() override;
    void onEnterDelete_() override;
    void onEnterSleep_() override;
    void preDelete3_(const PreDeleteArg& arg) override;
    void afterUpdateState_() override;

    /// Creates the actor's model from @a resource and tags it as an actor model. Returns whether
    /// the model was created.
    bool createModel_(gsys::ModelResource* resource, const sead::SafeString& name,
                      const gsys::Model::CreateArg& arg, sead::Heap* heap);
    /// Creates and locks the actor's model bind info from its placement's ModelBind link.
    /// Returns whether the bind info was set up (or was not needed).
    bool initModelBind(sead::Heap* heap);
    /// Fills @a arg with the number of skeletal and material animations that the actor's model
    /// list needs. The body (0x71011c9c80) has not been decompiled yet; only its signature is
    /// known.
    void getAnimationCreateArg(gsys::ModelAnimation::CreateArg* arg);
    /// Attaches @a model to this actor's model bind system (e.g. when an action re-parents a
    /// child actor's model to another actor). The body (0x71011c5630) has not been decompiled
    /// yet; only its signature is known.
    void attachModel(gsys::Model* model);
    /// Applies the actor's stasis flags and corresponding actor reference to a sub-model.
    void applyStasisFlagsToModel(gsys::Model* model);

    /// Advances the actor's pre-delete preparation: detaches it from its physical AI, stops its
    /// effects and bone control and releases its links. Returns whether the actor is ready to be
    /// deleted.
    bool prepareForPreDelete();

    sead::Atomic<bool>& getEventBlocked() { return mIsEventBlocked; }
    sead::Atomic<bool>& getInWater() { return mIsInWater; }
    sead::Atomic<int>& getFadeOutDeleteType() { return mFadeOutDeleteType; }
    float getWaterSurfaceY() const { return mWaterSurfaceY; }
    /// The material index of the ground or water the actor is currently in; 11 is lava.
    s32 getMaterial() const { return mMaterial; }
    s32 getSubMaterialIndex() const { return mSubMaterialIndex; }

    xlink::ActorEffects* getXLink() const { return mXLink; }

    /// Queues an action name borrowed until the actor's next effects refresh.
    void setXLinkActionName(const char* name, bool apply_speaker_balance, bool scale_priority);

    /// Sets a property on the actor's SLink user instance. Returns whether it was set.
    bool setXLinkPropertyValue(u32 idx, s32 value);

    /// Sets a float property on the actor's SLink user instance. Returns whether it was set.
    bool setXLinkPropertyValue(u32 idx, f32 value);

    /// Sets a property on the actor's ELink and SLink user instances.
    /// Unless @a force is true, the property is only set if it is already assigned.
    void setXLinkPropertyValue(u32 idx, f32 value, bool force);

    /// The actor's LOD state, or null if the actor has no LOD state.
    LodState* getLodState() const { return mLodState; }

    sead::BitFlag16& getDrawDistanceFlags() { return mDrawDistanceFlags; }

    PhysicsUserTag& getPhysicsUserTag() { return mPhysicsUserTag; }

    PhysicsConstraints& getConstraints() { return mConstraints; }

    /// The awareness source holder that carries the actor's own awareness state.
    AwarenessSourceHolder* getAwarenessSourceHolder() const { return mAwarenessSourceHolder; }

    /// Sets or clears the signal bit of the given map link type and notifies any actors that are
    /// linked to this actor with that type.
    void emitSignal(map::MapLinkDefType type, bool on);
    bool checkSignal(map::MapLinkDefType type) const;
    bool checkLinkSignal(map::MapLinkDefType type);
    /// Returns whether this actor has a placement link of type ForbidAttention.
    bool hasForbidAttentionLink() const;

    void emitBasicSigOn();
    void emitBasicSigOff();
    /// Broadcasts the "basic signal on" message to the actor's linked actors.
    /// The body (0x7100ee2050) has not been decompiled yet; only its signature is known.
    bool emitBasicSigOnMessage();
    /// Broadcasts the "basic signal off" message to the actor's linked actors.
    /// The body (0x7100ee20a4) has not been decompiled yet; only its signature is known.
    bool emitBasicSigOffMessage();
    bool hasPlacementLinkForBasicSig() const;
    /// Returns whether this actor has a placement link of type Remains.
    bool hasPlacementLinkWithTypeRemains() const;
    /// Returns whether this actor has a placement link of type AxisY.
    bool hasPlacementLinkWithTypeAxisY() const;
    /// Returns whether this actor has a placement link of type NAxisY.
    bool hasPlacementLinkWithTypeNAxisY() const;
    /// Returns whether this actor has a placement link of type Freeze.
    bool hasPlacementLinkWithTypeFreeze() const;
    bool checkBasicSig() const;
    bool checkLinkBasicSig();
    bool checkRemainsSignal() const;
    bool checkAxisXSignal() const;
    void emitSignalAxisY_1();
    void emitSignalAxisY_0();
    bool checkAxisYSignal() const;
    bool checkAxisZSignal() const;
    bool checkNAxisXSignal() const;
    void emitSignalNAxisY_1();
    void emitSignalNAxisY_0();
    bool checkNAxisYSignal() const;
    bool checkNAxisZSignal() const;
    void emitGimmickSuccessSignal_1();
    void emitGimmickSuccessSignal_0();
    bool checkGimmickSuccessSignal() const;
    bool checkLinkGimmickSuccessSignal();
    bool checkVelocityControlSignal() const;
    bool checkFreezeSignal() const;
    bool checkForbidAttentionSignal() const;
    bool hasForbidAttentionLink_0() const;

    /// Reads the boolean AI tree variable @a key, falling back to @a default_value when the actor
    /// has no AI or the variable is not set.
    bool getBoolParam(const sead::SafeString& key, bool default_value) const;
    /// Reads the boolean map unit parameter @a key, falling back to @a default_value.
    bool actorAIGetBool(const sead::SafeString& key, bool default_value) const;
    /// Reads the integer map unit parameter @a key, falling back to @a default_value.
    s32 actorAIGetInt(const sead::SafeString& key, s32 default_value) const;
    /// Returns the actor's maximum HP as configured in its GParamList, or 1 if it is unset.
    s32 getMaxHp_() const;

    /// Emits the "dead up" signal, drops the actor's life to zero and requests revival.
    void emitDeadUpLifeZeroAndSetRevival();

    /// Returns whether the actor is waiting for its "used" revival.
    bool isWaitRevivalForUsed() const;
    /// Returns whether the actor is waiting for its drops to revive.
    bool isWaitRevivalForDrop() const;
    /// Sets the flag that marks the actor as waiting for its drops to revive.
    void setRevivalFlagForDrop(bool set);
    /// Sets the flag that marks the actor as waiting for its "used" revival.
    void setRevivalFlagForUsed(bool set);

    /// Asks the drop manager to create this actor's drops.
    void createDrops(bool x, bool y);

    /// Creates the drop described by this actor's drop data, or re-creates it if the drop was
    /// marked as changed. Named after what it does; the original symbol is unnamed.
    void createDrop();

    /// Sets the XLink property @a event to @a value on both the ELink and the SLink user
    /// instance. Unless @a force is true, the property is only set if it is already assigned.
    void xlinkEventOn(s32 event, bool value, bool force);

    /// Called after the actor's model matrix was overwritten, either directly or through setMtx.
    /// Does nothing in the original: the call sites only mark where the transform changed.
    void onMtxUpdated();
    /// Resets the actor's placement (BYAML) iterator.
    void resetMubinBymlIter();
    /// Called when one of the actor's subsystems detects an invalid state, such as an invalid
    /// physics user tag parameter or a damage callback that is not registered. The logging the
    /// original performed has been excluded from the build, leaving an empty function.
    void onInvalidState();

    /// Deletes the actor if its placement object has been unlinked. Returns whether the actor is
    /// being deleted.
    bool deleteIfPlacementStuff();
    /// Decrements the timer that delays job pushes.
    void decrementSkipJobPushTimer();
    /// Finalises pre-delete preparation; always reports that it is done.
    PreDeletePrepareResult isDonePreparingForPreDelete();
    /// Enables or disables the velocity-related state. Called by the job push handling.
    void setVelocityControlEnabled(bool enabled);
    /// Handles model fade in/out and delete distance checks.
    void handleFadeAndDeleteDistance();
    /// Syncs this actor's model visibility and state flags with @a actor (the actor this actor
    /// is attached to).
    void syncModelVisibilityWithActor(Actor* actor);
    /// Fades the actor's model in or out and fades out the actors it is linked to.
    void handleModelFadeInOutAndFadeDelete();

    sead::TypedBitFlag<ActorFlag2>& getActorFlags2() { return mActorFlags2; }
    const sead::TypedBitFlag<ActorFlag2>& getActorFlags2() const { return mActorFlags2; }

    /// Per-actor override of the job types the actor is treated as special for.
    const sead::BitFlag8& getSpecialJobTypesMaskOverride() const {
        return mSpecialJobTypesMaskOverride;
    }

    /// Returns the impulse data recorded for this actor, if it has any.
    ImpulseBaseProcLink* getImpulseBaseProcLink() const { return mImpulseBaseProcLink; }

    /// Returns the object currently bound to this actor's model, or null if there is none.
    ActorBind* getModelBindInfo() const { return mModelBindInfo; }

    const mii::UMii* getUMii() const { return mUMii; }

    void onAiEnter(const char* name, const char* context);

    static constexpr size_t getCreatorListNodeOffset() {
        return offsetof(Actor, mCreatorActorListNode);
    }

    static constexpr size_t getVillagerListNodeOffset() {
        return offsetof(Actor, mVillagerListNode);
    }

    bool isUMii() const;
    /// Scale applied to animation-driven movement for UMii actors.
    f32 getUMiiMoveScale() const { return mUMiiMoveScale; }
    /// Returns the Mii's colour index, or -1 if the actor has no Mii data.
    s32 getMiiColorIndex() const;

protected:
    friend class ActorCreator;
    friend class ai::RootAi;
    friend class as::IntSelector;
    friend class uking::AutoPlacementMgr;
    friend class uking::MagneComponent;
    friend class uking::StasisMgr;
    friend class xlink::ActorEffects;

    struct ActorRef {
        Actor* actor;
        u32 flags;
    };

    struct Unk2 {
        s16 _0 = -1;
        s16 _2 = -1;
    };

    // FIXME: rename
    void job0_1();
    void job0_2();
    void job1_1();
    void job1_2();
    void job2_1();
    void job2_2();
    void job4();

    /// Advances the actor's AI and everything else that runs at the beginning of the Calc2 job.
    void job_common_calcAI_andMore();
    /// Emits the signals and messages that go with a change of the actor's attention state.
    void handleAttentionChange();
    /// Advances the actor's XLink effects, emitting the effects that are always active.
    void xlinkAlwaysEffectStuff();

    /* 0x190 */ sead::Atomic<phys::RigidBody*> mMainBody = nullptr;
    /* 0x198 */ sead::Atomic<phys::RigidBody*> mTgtBody = nullptr;
    /* 0x1a0 */ void* mAiInhibitor = nullptr;
    /* 0x1a8 */ evt::EventFlowMgr::ActorSlot* mEventActorSlot = nullptr;
    /* 0x1b0 */ ActorRef mSelfRef;
    /// Scheduling priority used for this actor's calc jobs; set by the actor class itself.
    /* 0x1c0 */ u32 mJobPriority = 3;

    /* 0x1c8 */ BaseProcJobHandlerDualT<Actor> mJob0{this, &Actor::job0_1, &Actor::job0_2};
    /* 0x238 */ BaseProcJobHandlerDualT<Actor> mJob1{this, &Actor::job1_1, &Actor::job1_2};
    /* 0x2a8 */ BaseProcJobHandlerDualT<Actor> mJob2{this, &Actor::job2_1, &Actor::job2_2};
    /* 0x318 */ BaseProcJobHandlerT<Actor> mJob4{this, &Actor::job4};

    /* 0x368 */ sead::ListNode mActiveActorListNode;
    /* 0x378 */ sead::ListNode mActorsThatLostPlacementObjListNode;
    /* 0x388 */ sead::ListNode mVillagerListNode;

    /* 0x398 */ sead::Matrix34f mMtx = sead::Matrix34f::ident;
    /* 0x3c8 */ sead::Matrix34f* mPhysicsMtx = nullptr;
    /* 0x3d0 */ sead::Matrix34f mHomeMtx = sead::Matrix34f::ident;
    /* 0x400 */ sead::Vector3f mVelocity{0, 0, 0};
    /* 0x40c */ sead::Vector3f mAngVelocity{0, 0, 0};
    /* 0x418 */ sead::Vector3f mScale{1, 1, 1};
    /* 0x424 */ float mDispDistanceSq;
    /* 0x428 */ float mDeleteDistanceSq = -1.0;
    /* 0x42c */ float mLoadDistance = -1.0;
    /* 0x430 */ sead::Vector3f mPreviousPos{0, 0, 0};
    /* 0x43c */ sead::Vector3f mPreviousPos2{0, 0, 0};
    /* 0x448 */ sead::Vector3f _448{0, 0, 0};
    /* 0x454 */ sead::Vector3f mCenterPos{0, 0, 0};
    /* 0x460 */ sead::Vector3f _460{0, 0, 0};
    /* 0x46c */ sead::Vector3f _46c{0, 0, 0};
    /* 0x478 */ sead::Vector3f _478;
    /* 0x484 */ sead::Vector3f mPreviousPos3{0, 0, 0};
    /* 0x490 */ float _490 = 0.0;
    /* 0x494 */ float _494 = 0.0;
    /* 0x498 */ Unk2 _498;
    /* 0x49c */ Unk2 _49c;
    /* 0x4a0 */ s16 _4a0 = -1;
    /* 0x4a2 */ s16 _4a2 = -1;
    /* 0x4a4 */ s16 _4a4 = -1;
    /* 0x4a6 */ s16 _4a6 = -1;
    /* 0x4a8 */ s16 _4a8 = -1;
    /* 0x4aa */ s16 _4aa = -1;
    /* 0x4ac */ s16 _4ac = -1;
    /* 0x4ae */ s16 _4ae = -1;
    /* 0x4b0 */ s16 _4b0 = -1;
    /* 0x4b2 */ s16 _4b2 = -1;
    /* 0x4b4 */ sead::Vector3f _4b4{0, 0, 0};
    /* 0x4c0 */ sead::Vector3f mEnterCalcPos{0, 0, 0};

    /* 0x4d0 */ ActorBind* mModelBindInfo = nullptr;
    /* 0x4d8 */ void* _4d8 = nullptr;
    /* 0x4e0 */ gsys::Model* mModel = nullptr;
    /* 0x4e8 */ float _4e8 = 1.0;
    /* 0x4ec */ float mStartModelOpacity = 0.0;
    /* 0x4f0 */ float mModelOpacity = 1.0;
    /* 0x4f4 */ float mModelEffectAmount = 0.0;
    /* 0x4f8 */ float mFadeInTimer = 0.0;
    /* 0x4fc */ float _4fc = 0.0;
    /* 0x500 */ sead::BoundBox3f mAabb{sead::Vector3f::zero, sead::Vector3f::zero};

    /* 0x518 */ sead::TypedBitFlag<ActorFlag2> mActorFlags2{};
    /* 0x51c */ sead::TypedBitFlag<ActorFlag2> mActorFlags2Prev{};
    /* 0x520 */ util::AtomicLongBitFlag<64, ActorFlag> mActorFlags{};

    /* 0x528 */ PhysicsUserTag mPhysicsUserTag{this};
    /* 0x540 */ sead::Atomic<bool> _540 = false;

    /* 0x548 */ AwarenessSourceHolder* mAwarenessSourceHolder = nullptr;
    /* 0x550 */ AwarenessInstance* mAwareness = nullptr;
    /* 0x558 */ ai::RootAi* mRootAi = nullptr;
    /* 0x560 */ as::ASList* mASList = nullptr;
    /* 0x568 */ xlink::ActorEffects* mXLink = nullptr;
    /* 0x570 */ ActorParam* mActorParam = nullptr;
    /* 0x578 */ phys::InstanceSet* mPhysics = nullptr;
    /* 0x580 */ PhysicsConstraints mConstraints;
    /* 0x598 */ LodState* mLodState = nullptr;
    /* 0x5a0 */ ActorBoneControl* mBoneControl = nullptr;
    /* 0x5a8 */ phys::StaticCompoundRigidBodyGroup* mFieldBodyGroup = nullptr;
    /* 0x5b0 */ sead::ListNode* mLinkedActorList = nullptr;
    /* 0x5b8 */ sead::Heap* mDualHeap = nullptr;   // TODO: rename
    /* 0x5c0 */ sead::Heap* mDualHeap2 = nullptr;  // TODO: rename
    /* 0x5c8 */ sead::Heap* mHeap = nullptr;       // TODO: rename
    /* 0x5d0 */ ActorUniqueName* mUniqueName = nullptr;
    /* 0x5d8 */ ActorAttention* mAttention = nullptr;
    /* 0x5e0 */ ActorMessageTransceiver mMsgTransceiver{*this, this};
    /* 0x638 */ Schedule* mSchedule = nullptr;

    /* 0x640 */ u32 mHashId = 0;
    /* 0x648 */ map::MubinIter mMapObjIter;

    /* 0x658 */ res::ModelResourceTextureCache* mModelResourceTextureCache = nullptr;
    /* 0x660 */ sead::Buffer<res::ModelTextureBinding*> mModelTextureBindings;
    /* 0x670 */ sead::Buffer<res::ResDerived> mModelResources;
    /// The number of entries of mModelResources that have been loaded successfully.
    /* 0x680 */ s8 mNumLoadedModelRes = 0;
    /// The number of model files whose resources are to be loaded into mModelResources.
    /* 0x681 */ s8 mNumModelRes = 0;
    /* 0x682 */ u8 _682 = 0;
    /* 0x683 */ u8 _683 = 0;
    /* 0x684 */ u8 mSkipJobPushTimer = 0;
    /* 0x685 */ sead::BitFlag8 mSpecialJobTypesMaskOverride;
    /* 0x686 */ s8 _686 = -1;
    /// Set on actors that a "Recreate" link points to; they refuse to sleep or be deleted
    /// until their placement object is removed.
    /* 0x687 */ sead::Atomic<bool> mIsWaitingForRecreate = false;
    /* 0x688 */ sead::Atomic<bool> mLifeInfiniteMaybe = false;
    /* 0x689 */ sead::Atomic<bool> _689 = false;
    /// Set when a velocity was assigned; the velocity is applied to the physics on entering
    /// the Calc state.
    /* 0x68a */ sead::Atomic<bool> mApplyVelocityOnEnterCalc = false;
    /* 0x68b */ sead::Atomic<bool> mNoFadeInCreate = false;
    /* 0x68c */ sead::Atomic<bool> mIsEventBlocked = false;
    /* 0x68d */ sead::Atomic<bool> _68d = false;
    /* 0x68e */ sead::Atomic<bool> mModelOpacityChanged = false;
    /* 0x68f */ sead::Atomic<bool> mIsInWater = false;
    /* 0x690 */ bool _690 = false;
    /* 0x691 */ bool _691 = false;
    /* 0x694 */ sead::Atomic<int> mFadeOutDeleteType = 0;
    /* 0x698 */ sead::Atomic<u32> mFadeOutSleepFlags;
    /* 0x6a0 */ world::ActorWorldInfo* mWorldInfo = nullptr;
    /* 0x6a8 */ Chemical* mChemical = nullptr;
    /* 0x6b0 */ phys::Reaction* mReaction = nullptr;
    /* 0x6b8 */ reaction::ContactReactionUnit* mContactReactionUnit = nullptr;
    /* 0x6c0 */ UMiiModelLink mUMiiModelLink{this};
    /* 0x6d0 */ float _6d0 = 0.0;
    /* 0x6d8 */ void* _6d8 = nullptr;
    /* 0x6e0 */ float _6e0 = 0.0;
    /* 0x6e4 */ float _6e4 = 0.0;
    /* 0x6e8 */ float _6e8 = -1.0;
    /* 0x6ec */ int _6ec = 0;
    /* 0x6f0 */ float mWaterSurfaceY = -1.0;
    /* 0x6f4 */ float _6f4 = 0.0;
    /* 0x6f8 */ float _6f8 = 0.0;
    /* 0x6fc */ s32 mMaterial = 0;
    /* 0x700 */ s32 mSubMaterialIndex = 0;
    /* 0x708 */ ImpulseBaseProcLink* mImpulseBaseProcLink = nullptr;
    /* 0x710 */ sead::TypedBitFlag<StasisFlag> mStasisFlags;  // TODO: probably need to rename this
    /* 0x714 */ float mLodLoadDistanceMultiplier = 1.0;
    /* 0x718 */ float mStasisCancelDeleteWaitTime = 0.0;
    /* 0x71c */ sead::BitFlag32 mSignals;
    /// Non-zero when the actor uses the lower Magnesis velocity limit.
    /* 0x720 */ sead::BitFlag32 mMagneForceFlags;
    /* 0x728 */ void* _728 = nullptr;
    /* 0x730 */ u16 _730 = 0;
    /* 0x732 */ sead::BitFlag16 mDrawDistanceFlags;
    /* 0x738 */ BaseProcLink _738;
    /* 0x748 */ BaseProcLink mCreateArgBaseProcLink;
    /* 0x758 */ sead::IDelegate2<Actor*, s32>* mActorEventDelegate = nullptr;
    /* 0x760 */ xlink2::Handle _760;
    /* 0x770 */ xlink2::Handle _770;
    /* 0x780 */ xlink2::Handle mSwordBlurHandle;
    /* 0x790 */ xlink2::Handle _790;
    /* 0x7a0 */ sead::Vector3f _7a0 = sead::Vector3f::zero;

    /* 0x7b0 */ ActorCreator* mCreator{};
    /* 0x7b8 */ sead::ListNode mCreatorActorListNode;
    /* 0x7c8 */ map::Object* mMapObject{};

    /* 0x7d0 */ sead::Matrix34f* mAnimDrivenTransform = nullptr;
    /* 0x7d8 */ bool _7d8 = false;

    /* 0x7e0 */ ActorEditorNode mActorEditorNode;
    /* 0x810 */ sead::Buffer<void*> mUMiiBones;  // FIXME: type
    /* 0x820 */ mii::UMii* mUMii = nullptr;
    /* 0x828 */ mii::HylianInfo* mUMiiHylianInfo = nullptr;

    /* 0x830 */ float mUMiiMoveScale = 1.0;
    /* 0x834 */ int mMiiMouthType = 0;
    /* 0x838 */ int mMiiEyebrowType = 0;

private:
    enum class HandleMessageResult {
        NotHandled,
        Handled,
        HandledAndRefreshState,
    };

    HandleMessageResult doHandleMessage_(const Message& message);
};
KSYS_CHECK_SIZE_NX150(Actor, 0x840);

BaseProcLink& getDummyBaseProcLink();

/// Returns the bone control of @a actor, or nullptr if the actor has none.
BoneControl* getBoneControlImpl(Actor* actor);

}  // namespace act

}  // namespace ksys
