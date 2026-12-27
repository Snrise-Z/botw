#pragma once

#include <container/seadTList.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/System/actMessageReceiverGiveUpPosOnNavMesh.h"
#include "Game/Actor/System/actMessageReceiverNoAvoidDanger.h"
#include "Game/Actor/System/actMessageReceiverNoRoamReturn.h"
#include "Game/Actor/System/actMessageReceiverNoSleepSchedule.h"
#include "Game/Actor/System/actMessageReceiverWolfLinkTargetEnd.h"
#include "Game/Actor/System/actMessageReceiverWolfLinkTargetStart.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actEnemyAttackInterval.h"
#include "Game/Actor/actEnemyEyeLidBones.h"
#include "Game/Actor/actHorseRideInfo.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "Game/Actor/actTargetInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class LifeRecoverInfo;
class WeaponBase;
}  // namespace ksys::act

namespace uking::act {

/// Returns the fallback weapon name for the given equipment item name, which the caller passes in
/// when creating an initial weapon (the item name is not "Default").
/// The body (0x710073de80) has not been decompiled yet.
const char* getFallbackBokoWeaponName(const sead::SafeString& name);

class AnimalSupportNormalCalculator;
class EnemyDamageStatus;
class EnemyNavCostModifier;
class NavSearchControl;
class RideableBase;
class ClothReactionUnit;

/// Returns the attack power that @a actor's enemy parameters specify.
s32 getEnemyAtkPower(ksys::act::Actor* actor);

class Enemy : public CombatActor {
    SEAD_RTTI_OVERRIDE(Enemy, CombatActor)
public:
    explicit Enemy(const ksys::act::BaseProc::CreateArg& arg);
    ~Enemy() override;

    static Enemy* construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap);

    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, int flags);

    /// Returns whether the actor accessed by @a accessor is a valid target for @a actor, e.g. one
    /// that @a actor is allowed to attack.
    /// The body (0x710001a9a4) has not been decompiled yet; only its signature is known.
    static bool isEnemyTargetActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                        ksys::act::Actor* actor);

    /// Returns whether the enemy's weapon has already been dropped.
    /// The body (0x7100731dac) has not been decompiled yet.
    static bool isWeaponAlreadyDropped(const Enemy* enemy);

    /// Marks that the enemy's weapon has been dropped.
    /// The body (0x7100731cd8) has not been decompiled yet.
    static void setDroppedWeaponFlag(Enemy* enemy);

    /// Requests that the notice UI state be set to @a state for at least @a duration seconds.
    /// Only requests with a state at least as high as the pending one are applied.
    void requestNoticeUIState(s32 state, f32 duration) override;

    /// Returns the notice UI state that is currently applied.
    s32 getNoticeUIState() const override;

    /// Returns the enemy's parts actor list.
    /// final so that accesses through a concrete Enemy are devirtualized, as in the original.
    ksys::act::ActorParts* getPartsActorList() final override { return &mPartsActorList; }

    /// Returns whether the actor accessed by @a accessor has a parts actor named @a name whose
    /// proc link has been acquired.
    /// The body (0x710001aaa8) has not been decompiled yet; only its signature is known.
    static bool hasEnemyPartsActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                        sead::SafeStringBase<char>* name);

    /// Returns the enemy's ride information, if it has any.
    FootRotationRideInfo* getRideInfo() override;

    /// Returns the enemy's damage status, which tracks its element states.
    void* getElementState(u32 state);

    /// Returns whether the enemy should always use the small ragdoll.
    bool isForceSmallRagdoll() override;
    void setForceSmallRagdoll(bool enabled) { mFlags.changeBit(9, enabled); }

    /// Returns whether the enemy uses the horse rider parameters.
    bool usesHorseRiderParams() const override;

    AnimalSupportNormalCalculator* getAnimalSupportNormalCalculator() const {
        return mAnimalSupportNormalCalculator;
    }

    TargetInfo& getTargetInfo() { return mTargetInfo; }
    const TargetInfo& getTargetInfo() const { return mTargetInfo; }
    const sead::Vector3f& getInterestTargetLookAtPos() const { return mInterestTargetLookAtPos; }

    EnemyEyeLidBones& getEyeLidBones() { return mEyeLidBones; }

    /// Returns whether the weapon in slot @a slot is currently held by the player.
    /// The body (0x7100016284) has not been decompiled yet; only its signature is known.
    bool isWeaponSlotTakenByPlayerMaybe(s32 slot);

    /// Returns whether the weapon in slot @a slot was lost (dropped or destroyed).
    bool isWeaponSlotLostMaybe(s32 slot);

    /// Tests a weapon type against the EnemyRace EquipableWeapon mask.
    bool canEquipWeaponType(s32 type) const {
        return (mEquipableWeaponMask & (1u << (u32(type) & 0x1f))) != 0;
    }

    /// Adds @a weapon to the list of weapons the enemy has searched for.
    bool addSearchedWeapon(ksys::act::Actor* weapon);

    /// Removes the entry for @a weapon from the list of weapons the enemy has searched for.
    void removeSearchedWeapon(ksys::act::Actor* weapon);

    /// Removes @a link from the list of weapons the enemy has searched for, if it is in it.
    /// The body (0x7100019d38) has not been decompiled yet; only its signature is known.
    void removeSearchedWeaponLink(const ksys::act::BaseProcLink& link);

    /// Adds @a link to the list of weapons the enemy has searched for, replacing the link in the
    /// first slot that is no longer valid if all slots are in use.
    /// @return whether @a link is linked to an actor; a link without an actor is not added and
    ///         the function returns false.
    /// The body (0x7100019a9c) has not been decompiled yet; only its signature is known.
    bool addSearchedWeaponLink(const ksys::act::BaseProcLink& link);

    /// Returns the number of weapon slots the enemy has.
    u32 getNumWeaponSlots() const { return mNumWeaponSlots; }

    /// Returns the array of weapon slot links; it has getNumWeaponSlots() entries.
    ksys::act::BaseProcLink* getWeaponSlots() { return mWeaponSlots; }

    /// Returns whether the enemy is currently blocking with its shield.
    bool isGuard() override;

    /// Equips the weapon created by createInitialWeapons in the given slot.
    virtual bool equipCreatedWeaponMaybe(s32 slot, ksys::act::WeaponBase* weapon);

    /// Creates the damage status of the enemy, which tracks its element states. Enemies with
    /// status damage parameters get a status that handles elemental damage.
    virtual DamageStatus* createDamageStatus(sead::Heap* heap);

    /// Creates the nav mesh cost modifier of the enemy, which depends on whether the enemy is
    /// prey or not.
    virtual EnemyNavCostModifier* createNavCostModifier(sead::Heap* heap);

    /// Adjusts the damage reaction information of the enemy. Enemies do not need to do anything.
    virtual void modifyDamageReactionInfo();

    /// Deletes the enemy, creates its drop and emits a "KillEnemy" play report.
    void deleteAndCreateDropAndEmit(s32 delete_reason) override;

    /// Increments the number of enemies of this type that the player has defeated.
    void incrementDefeatedCount();

    /// Increments the number of arrows this enemy has shot, up to the limit set in its info data.
    /// The body (0x7100016494) has not been decompiled yet; only its signature is known.
    void incrementShotArrowCount();

    /// Increments the number of giants or sandworms that the player has defeated.
    void incrementGiantOrSandwormDefeatCount();

    InitResult init_() override;
    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) override;
    bool startPreparingForPreDelete_() override;
    void onPreDeleteStart_(PrepareArg& arg) override;
    bool shouldUnload(u32* out_reason) override;
    bool handleActorMessage(const ksys::Message* message) override;
    void onDeleteRequested_(ksys::act::BaseProc::DeleteReason reason) override;

    /// Called when the enemy's calc setup begins.
    void enterCalcSetup() override;
    /// Called when the enemy enters the calc state.
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    /// Updates the enemy's velocity, angular velocity and transform from its physics.
    void updateMtxFromPhysics() override;
    /// Writes the matrix the enemy is positioned with into @a out.
    void getPhysicsMtx(sead::Matrix34f* out) override;
    /// Returns the enemy's life recovery information, if it is enabled.
    ksys::act::LifeRecoverInfo* getLifeRecoverInfo() override;
    /// Returns the actor the enemy can be ridden on, if it is rideable.
    uking::act::Rideable* getRideable() override;
    /// Returns the actor the enemy can be ridden on, without checking its type.
    uking::act::Rideable* getRideableUnchecked() override;
    /// Returns the link of the actor riding the enemy, if the enemy can be ridden.
    uking::act::Rideable::ProcLink* getRiderLink() override;
    /// Advances the enemy's bone control and reports whether it succeeded.
    bool calcBoneControl() override;
    /// Called before the enemy's calc begins; @a setter overrides the delta timing.
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    /// Called after the enemy's calc begins; @a setter overrides the delta timing.
    void postCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;

    /// A non-owning subscription to the enemy's effect refresh pass.
    class FrameEndCallback {
    public:
        virtual void update(ksys::act::Actor* actor) = 0;

    protected:
        ~FrameEndCallback() = default;
    };

    void appendFrameEndCallback(sead::TListNode<FrameEndCallback*>* node) {
        mFrameEndCallbacks.pushBack(node);
    }

    /// Invokes the frame end callbacks and refreshes the enemy's effects.
    void refreshEffects() override;

    /// Forwards an event join request to the actors linked to this enemy.
    void forwardEventJoinRequest(void* request) override;

    /// Equips the enemy with its initial weapons.
    bool createInitialWeapons() override;

    /// Equips @a weapon in the given slot. Both flags are ignored by the original.
    bool equipWeapon(s32 slot, ksys::act::WeaponBase* weapon, bool, bool) override;
    /// Writes the name of the arrow the enemy shoots into @a out.
    bool getArrowName(sead::BufferedSafeString* out) const override;
    /// Returns the name of the equipment item parameter of @a slot, or null if there is none.
    const char* getEquipItemParamName(s32 slot) const override;
    /// Returns the enemy's inverse kinematics controller, if it has one.
    void* getIkController() override;

    /// Acquires @a weapon into the link of the weapon slot @a slot.
    void setWeaponProcLink(s32 slot, ksys::act::BaseProc* weapon);

    /// Marks the necklace slot @a flag as worn.
    void setNecklaceFlag(s32 flag);
    /// Returns whether the necklace slot @a flag is worn.
    bool checkNecklaceFlag(s32 flag) const;

    bool shouldSkipASBlend() const { return mFlags.isOnBit(10); }

private:
    /* 0x0c30 */ u8 _c30[0x08];
    /* 0x0c38 */ u32 mNumWeaponSlots{};
    /* 0x0c40 */ ksys::act::BaseProcLink* mWeaponSlots{};
    /* 0x0c48 */ TargetInfo mTargetInfo;
    /* 0x0ce8 */ u8 _ce8[0x88];

public:
    /// The actors the enemy has noticed, together with the flags they were noticed for. The
    /// first eight bytes of the storage hold the enemy's back-pointer to itself.
    /* 0x0d70 */ uking::act::NoticedActorLinks mNoticedActorLinks{};

    /// Link to the actor the enemy is currently interested in, used together with the target
    /// info to pick which actor to react to.
    /* 0x0e08 */ ksys::act::BaseProcLink mInterestTargetLink;

    /// Transform of the actor linked by mInterestTargetLink.
    /* 0x0e18 */ sead::Matrix34f mInterestTargetMtx;

    /// Offset subtracted from the interest target's position when mInterestTargetOffsetEnabled is
    /// set.
    /* 0x0e48 */ sead::Vector3f mInterestTargetOffset;

private:
    /// Absolute look-at position used when the interest target has no relative offset.
    /* 0x0e54 */ sead::Vector3f mInterestTargetLookAtPos;
    /* 0x0e60 */ u32 mField_e60{};
    /* 0x0e64 */ u8 mField_e64{};

public:
    /// Whether the interest target's position is offset by mInterestTargetOffset.
    /* 0x0e65 */ u8 mInterestTargetOffsetEnabled{};

public:
    /// Time during which the enemy is not allowed to start an attack.
    /* 0x0e68 */ ksys::Timer mGlobalNoAtkTimer;

    /// How long the enemy stays interested in a suspicious object it has noticed.
    /* 0x0e74 */ f32 mSuspiciousObjectTime{};

private:
    /// The enemy's damage status, which tracks its element states.
    /* 0x0e78 */ DamageStatus* mDamageStatus{};

public:
    NavSearchControl* getNavSearchControl() const { return mNavSearchControl; }

    /// Returns the link to the weapon in slot @a slot, or the link to slot 0 if the enemy has no
    /// such slot. Used by the weapon-changing actions.
    ksys::act::BaseProcLink& getWeaponSlotLink(s32 slot) {
        if (static_cast<u32>(slot) < mNumWeaponSlots)
            return mWeaponSlots[slot];
        return mWeaponSlots[0];
    }

    /// Returns whether the weapon in @a slot is equipped.
    bool isWeaponEquipped(s32 slot) const { return mEquippedWeaponMask.isOnBit(slot); }

    /// Marks the weapon in slot @a slot as no longer equipped.
    void resetEquippedWeaponSlotMaybe(s32 slot) { mEquippedWeaponMask.resetBit(slot); }

private:
    /// Slots whose weapon has been equipped.
    /* 0x0e80 */ sead::BitFlag8 mEquippedWeaponMask;
    /// Slots whose weapon actor has been created by createInitialWeapons.
    /* 0x0e81 */ sead::BitFlag8 mCreatedWeaponMask;
    /// Flags for the enemy's animation and ragdoll behaviour.
    /* 0x0e82 */ sead::BitFlag16 mFlags;

public:
    /// State flags describing how the interest target was acquired.
    /* 0x0e84 */ sead::BitFlag32 mInterestTargetFlags;

private:
    /* 0x0e88 */ void* mField_e88{};

public:
    /// State of the enemy's life gage (HP bar). HideLifeGage and disableActorPhysicsAndTargeting
    /// save the previous value, store 1 while the gage must not be shown, and restore it
    /// afterwards; the Vanish action stores 1 as well.
    /* 0x0e90 */ u32 mLifeGageState{};

private:
    /* 0x0e98 */ sead::SafeString mField_e98;
    /* 0x0ea8 */ ksys::act::BaseProcLink mSearchedWeapons[8]{};

public:
    /// The attack interval category the enemy last picked, used to keep consecutive attacks
    /// varied.
    /* 0x0f28 */ EnemyAttackInterval mAttackInterval;

private:
    /* 0x0f38 */ void* mField_f38{};

    /// The notice UI state that is currently applied.
    /* 0x0f40 */ s32 mNoticeUIState{};
    /// The notice UI state that has been requested but not applied yet.
    /* 0x0f44 */ s32 mRequestedNoticeUIState = -1;
    /// How long the requested notice UI state should be shown.
    /* 0x0f48 */ f32 mRequestedNoticeUIDuration{};
    /* 0x0f4c */ f32 mField_f4c{};
    /* 0x0f50 */ f32 mField_f50 = -1.0f;
    /* 0x0f54 */ u16 mEquipableWeaponMask{};

    /// Back-pointers to this enemy.
    /* 0x0f58 */ Enemy* mField_f58 = this;

    /// The bone handles and the state of the enemy's eye lids.
    /* 0x0f60 */ EnemyEyeLidBones mEyeLidBones;

    /// The enemy's ride information, created for enemies that can be ridden.
    /* 0x10f8 */ FootRotationRideInfo* mRideInfo{};
    /// Link to the horse the enemy rides; the horse actor is created from the
    /// "RideHorseName" map unit parameter.
    /* 0x1100 */ ksys::act::BaseProcLink mRideHorseLink;

    /// Callbacks that the enemy invokes, with itself as the argument, at the end of every frame.
    /* 0x1110 */ sead::TList<FrameEndCallback*> mFrameEndCallbacks;

    /// The enemy's parts actor list.
    /* 0x1128 */ ksys::act::ActorParts mPartsActorList;
    /* 0x1140 */ u8 _1140[0x08];

    /* 0x1148 */ u8 _1148[0x18];
    /// The nav mesh cost modifier of the enemy.
    /* 0x1160 */ EnemyNavCostModifier* mNavCostModifier{};
    /// The actor this enemy can be ridden on, if it is rideable.
    /* 0x1168 */ RideableBase* mRideable{};
    /* 0x1170 */ void* mField_1170{};
    /* 0x1178 */ u32 mField_1178{};
    /// Link to the actor bound to the enemy; it is created from the "BindActor" parameters.
    /* 0x1180 */ ksys::act::BaseProcLink mBindActorLink;
    /* 0x1190 */ void* mField_1190{};
    /* 0x1198 */ AnimalSupportNormalCalculator* mAnimalSupportNormalCalculator{};
    /* 0x11a0 */ u32 mField_11a0{};
    /* 0x11a8 */ sead::CriticalSection mField_11a8;
    /* 0x11e8 */ ksys::act::BaseProcLink mField_11e8;
    /* 0x11f8 */ sead::Matrix34f mField_11f8;
    /* 0x1228 */ sead::Vector3f mField_1228;
    /* 0x1234 */ sead::Vector3f mField_1234;
    /* 0x1240 */ u32 mField_1240{};
    /* 0x1244 */ u8 mField_1244{};
    /* 0x1245 */ u8 mField_1245{};
    /* 0x1246 */ u8 _1246[0x02];
    /* 0x1248 */ u8 mField_1248{};
    /* 0x1249 */ u8 _1249[0x07];

protected:
    /// The cloth reaction unit that reacts to the enemy's movements.
    /* 0x1250 */ ClothReactionUnit* mClothReactionUnit{};

private:
    /// Receivers for the messages that the Wolf Link AI sends to the enemy it attacks.
    /* 0x1258 */ MessageReceiverWolfLinkTargetEnd mWolfLinkTargetEndReceiver;
    /* 0x1290 */ MessageReceiverWolfLinkTargetStart mWolfLinkTargetStartReceiver;
    /* 0x12c8 */ u32 mField_12c8{};
    /* 0x12d0 */ NavSearchControl* mNavSearchControl{};
    /// The enemy's cloth reaction unit or inverse kinematics controller.
    /* 0x12d8 */ void* mField_12d8{};
    /* 0x12e0 */ sead::Matrix34f mField_12e0;
    /* 0x1310 */ f32 mField_1310[6] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    /* 0x1328 */ u64 mField_1328{};
    /* 0x1330 */ u64 mField_1330{};
    /* 0x1338 */ u32 mField_1338{};
    /* 0x1340 */ ksys::phys::MaterialMask mMaterialMask_1340{0u};
    /* 0x1358 */ ksys::phys::MaterialMask mMaterialMask_1358{0u};
    /* 0x1370 */ void* mField_1370[6]{};
    /* 0x13a0 */ u32 mField_13a0{};
    /* 0x13a4 */ u8 mField_13a4 = 6;
    /* 0x13a8 */ ksys::act::BaseProcLink mField_13a8;
    /* 0x13b8 */ u8 mField_13b8{};
    /* 0x13b9 */ u8 mField_13b9{};
    /* 0x13ba */ u8 _13ba[0x06];
    /* 0x13c0 */ ksys::act::LifeRecoverInfo* mLifeRecoverInfo{};

    /// Receivers for the messages that control the enemy's AI state.
    /* 0x13c8 */ MessageReceiverNoRoamReturn mNoRoamReturnReceiver;
    /* 0x1408 */ MessageReceiverNoSleepSchedule mNoSleepScheduleReceiver;
    /* 0x1448 */ MessageReceiverNoAvoidDanger mNoAvoidDangerReceiver;
    /* 0x1488 */ MessageReceiverGiveUpPosOnNavMesh mGiveUpPosOnNavMeshReceiver;
};
KSYS_CHECK_SIZE_NX150(Enemy, 0x14c8);

}  // namespace uking::act
