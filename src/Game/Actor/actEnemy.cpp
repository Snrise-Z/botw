#include "Game/Actor/actEnemy.h"

#include <heap/seadHeap.h>
#include <new>

#include "Game/Actor/Damage/actClothReactionUnit.h"
#include "Game/Actor/Damage/actCommonDamageStatus.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actEnemyDamageStatus.h"
#include "Game/Actor/Damage/actRegisteredEnemyList.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actEnemyNavCostModifier.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actLifeRecoveryInfo.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Ecosystem/ecoLevelSensor.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/PlayReportMgr.h"

namespace uking::act {

namespace {
/// Forces the compiler to emit the out-of-line copy of the inline getPartsActorList(), which
/// other translation units inline (as in the original). The copy is needed because Enemy has no
/// key function yet: its constructor and destructor are not decompiled.
using GetPartsActorListFn = ksys::act::ActorParts* (Enemy::*)();
[[maybe_unused]] const GetPartsActorListFn cGetPartsActorList = &Enemy::getPartsActorList;
}  // namespace

EnemyNavCostModifier::~EnemyNavCostModifier() = default;

void Enemy::requestNoticeUIState(s32 state, f32 duration) {
    if (mRequestedNoticeUIState > state)
        return;

    mRequestedNoticeUIState = state;
    mRequestedNoticeUIDuration = duration;
}

s32 Enemy::getNoticeUIState() const {
    return mNoticeUIState;
}

FootRotationRideInfo* Enemy::getRideInfo() {
    return mRideInfo;
}

void* Enemy::getElementState(u32 state) {
    return mDamageStatus;
}

bool Enemy::isForceSmallRagdoll() {
    return mFlags.isOnBit(9);
}

bool Enemy::usesHorseRiderParams() const {
    return mInterestTargetFlags.isOnBit(13);
}

void Enemy::modifyDamageReactionInfo() {}

Enemy* Enemy::construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Enemy(arg);
}

// NON_MATCHING: the compiler keeps the constructor's virtual table and owner stores at the
// allocation site instead of sinking them into the non-prey branch, and swaps two registers;
// the calls and the control flow are identical.
EnemyNavCostModifier* Enemy::createNavCostModifier(sead::Heap* heap) {
    const bool is_prey = ksys::act::isPreyOrSwarm(this);

    auto* modifier = new (heap, 8) EnemyNavCostModifier(this);
    if (is_prey)
        initPreyNavCostModifier(modifier);

    return modifier;
}

DamageStatus* Enemy::createDamageStatus(sead::Heap* heap) {
    if (hasAnyStatusDamageParam(this))
        return new (heap, 8) EnemyDamageStatus(this);

    return new (heap, 8) CommonDamageStatus(this);
}

void Enemy::deleteAndCreateDropAndEmit(s32 delete_reason) {
    if (auto* mgr = ksys::PlayReportMgr::instance())
        mgr->reportDebug("KillEnemy", getName().cstr());

    incrementDefeatedCount();
    Actor::deleteAndCreateDropAndEmit(delete_reason);
}

void Enemy::onPreDeleteStart_(PrepareArg& arg) {
    ksys::act::ActorLinkConstDataAccess bind_actor_accessor;
    if (ksys::act::acquireActor(&mBindActorLink, &bind_actor_accessor))
        bind_actor_accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    mBindActorLink.reset();

    ksys::act::ActorLinkConstDataAccess ride_horse_accessor;
    if (ksys::act::acquireActor(&mRideHorseLink, &ride_horse_accessor))
        ride_horse_accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    mRideHorseLink.reset();
}

void Enemy::refreshEffects() {
    for (auto it = mFrameEndCallbacks.begin(); it != mFrameEndCallbacks.end(); ++it)
        (*it)->invoke(this);

    Actor::refreshEffects();
}

bool Enemy::startPreparingForPreDelete_() {
    if (!CombatActor::startPreparingForPreDelete_())
        return false;

    uking::act::unbindEnemyEyeLidBones(&mEyeLidBones);

    // The callbacks cannot be invoked anymore once the enemy is deleted.
    auto* end = &*mFrameEndCallbacks.robustEnd();
    for (auto* node = &*mFrameEndCallbacks.robustBegin(); node != end;) {
        auto* next = static_cast<sead::TListNode<sead::IDelegate1<Enemy*>*>*>(node->next());
        mFrameEndCallbacks.erase(node);
        node = next;
    }

    if (mFlags.isOnBit(1)) {
        if (auto* mgr = DamageInfoMgr::instance())
            setRegisteredEnemyState(&mgr->getRegisteredEnemyList(), this, 2);
        mFlags.resetBit(1);
    }

    if (mClothReactionUnit)
        mClothReactionUnit->unbindBoneHandles();

    // Delete the actor that this enemy is riding, if there is one.
    if (auto* ride_info = mRideInfo) {
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(
                ride_info->mRiddenActorLink.getProc(nullptr, ride_info->mOwner)))
            actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    if (auto* physics = getPhysics()) {
        if (auto* controller = physics->getCharacterController()) {
            if (controller->isRigidBodyAddedToWorld()) {
                if (!controller->removeRigidBodiesFromWorldAndResetLinks())
                    return false;
            }
        }
    }

    return true;
}

const char* Enemy::getEquipItemParamName(s32 slot) const {
    sead::FixedSafeString<32> key;
    key.format("EquipItem%d", slot + 1);

    sead::SafeString value;
    if (!mRootAi->getMapUnitParam(&value, key))
        return nullptr;

    if (value == "Default")
        return nullptr;

    if (!mFlags.isOnBit(7))
        return value.cstr();

    if (slot != 0 || !mFlags.isOnBit(8))
        return nullptr;

    return getFallbackBokoWeaponName(value);
}

// NON_MATCHING: only code generation differs. The compiler emits an extra vptr store for the
// ActorInstParams local (the base InstParamPack constructor's store is not folded into the
// derived one), which keeps one more pointer live and therefore moves the locals to different
// stack slots and reallocates two registers. Logic and control flow are identical.
bool Enemy::createInitialWeapons() {
    mCreatedWeaponMask.makeAllZero();

    if (isWeaponAlreadyDropped(this)) {
        mFlags.setBit(7);
        if (!mFlags.isOnBit(8))
            return true;
    }

    // The original fetches the weapon array before the loop and at the end of every iteration;
    // the returned pointer is not used.
    getWeapons();
    for (s32 slot = 0; slot < 6; ++slot) {
        const char* name = getEquipItemParamName(slot);
        if (name) {
            ksys::eco::WeaponModifier modifier = ksys::eco::WeaponModifier::None;
            if (!mFlags.isOnBit(7)) {
                const s32 judge_type = actorAIGetInt("SharpWeaponJudgeType", 0);
                modifier = ksys::act::getRandomWeaponModifier(judge_type, name);

                s32 sensor_mode = 0;
                if ((mMapObjIter.tryGetParamIntByKey(&sensor_mode, "LevelSensorMode") &&
                     sensor_mode > 0) ||
                    getName().startsWith("Enemy_Guardian_Mini")) {
                    const char* scaled_name;
                    ksys::eco::WeaponModifier scaled_modifier;
                    if (ksys::eco::Ecosystem::instance()->getLevelSensor()->scaleWeapon(
                            name, modifier, &scaled_name, &scaled_modifier, this)) {
                        name = scaled_name;
                        modifier = scaled_modifier;
                    }
                }
            }

            ActorInstParams params;
            params->add(mMtx, "@M");
            ksys::act::ActorCreator::addScale(params, mScale.x);
            params->add(-1, "Life");
            params->add(false, "IsPlayerPut");
            params->add(static_cast<s32>(modifier), "SharpWeaponJudgeType");

            auto* created = ksys::act::ActorCreator::instance()->createActor(
                name, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true,
                false);
            auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(created);
            if (!weapon) {
                if (created)
                    created->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
                return false;
            }

            getWeaponSlotLink(slot).acquire(weapon, false);
            mCreatedWeaponMask.setBit(slot);

            if (ksys::act::hasTag(this, ksys::act::tags::RegisterButDontEquipWeapon))
                setWeaponProcLink(slot, weapon);
            else if (!equipWeapon(slot, weapon, false, false))
                return false;
        }

        getWeapons();
    }

    return true;
}

void Enemy::setWeaponProcLink(s32 slot, ksys::act::BaseProc* weapon) {
    getWeaponSlotLink(slot).acquire(weapon, false);
    mFlags.setBit(12);
}

uking::act::Rideable* Enemy::getRideable() {
    return sead::DynamicCast<Rideable>(mRideable);
}

// NON_MATCHING: only code generation differs. Because the inlined getProcLink() accessor is
// called on the cast pointer, the compiler assumes the pointer is non-null inside the accessor
// and merges the null check into the address computation instead of testing the pointer
// separately. The result is identical.
uking::act::Rideable::ProcLink* Enemy::getRiderLink() {
    auto* rideable = sead::DynamicCast<Rideable>(mRideable);
    if (!rideable)
        return nullptr;
    return &rideable->getProcLink();
}

uking::act::Rideable* Enemy::getRideableUnchecked() {
    return static_cast<Rideable*>(mRideable);
}

ksys::act::LifeRecoverInfo* Enemy::getLifeRecoverInfo() {
    if (!mLifeRecoverInfo)
        return nullptr;

    // The volatile keeps the bit index in memory so the original's stack store/reload is
    // reproduced.
    const volatile s32 bit = ksys::act::LifeRecoverInfo::FlagBit_Enabled;
    const u8 mask = sead::BitFlag8::makeMask(bit);
    const sead::BitFlag8 flags(mLifeRecoverInfo->mFlags);
    if (flags.isOff(mask))
        return nullptr;
    return mLifeRecoverInfo;
}

void Enemy::updateMtxFromPhysics() {
    sead::Vector3f velocity;
    sead::Matrix34f mtx;

    auto* controller = getCharacterController();
    if (controller && !mInterestTargetFlags.isOnBit(11)) {
        controller->getVelocity(&velocity);
        mVelocity = velocity * (1.0f / 30.0f);

        controller->getAngularVelocity(&velocity);
        mAngVelocity = velocity * (1.0f / 30.0f);

        controller->getRigidBodyTransform(&mtx);
    } else {
        ksys::phys::RigidBody* body = mMainBody;
        if (!body)
            return;

        body->getLinearVelocity(&velocity);
        mVelocity = velocity * (1.0f / 30.0f);

        body->getAngularVelocity(&velocity);
        mAngVelocity = velocity * (1.0f / 30.0f);

        body->getTransform(&mtx);
    }

    mMtx = mtx;
    onMtxUpdated();
}

void Enemy::getPhysicsMtx(sead::Matrix34f* out) {
    ksys::phys::RigidBody* body = mMainBody;
    if (body && mInterestTargetFlags.isOnBit(11)) {
        body->getTransform(out);
        return;
    }

    Actor::getPhysicsMtx(out);
}

bool Enemy::equipWeapon(s32 slot, ksys::act::WeaponBase* weapon, bool, bool) {
    if (!CombatActor::equipWeapon(slot, weapon, false, false))
        return false;

    if (!mFlags.isOnBit(7) && mCreatedWeaponMask.isOnBit(slot) &&
        !getWeaponSlotLink(slot).hasProcById(weapon)) {
        setDroppedWeaponFlag(this);
        mFlags.setBit(7);
    }

    getWeaponSlotLink(slot).acquire(weapon, false);
    mEquippedWeaponMask.setBit(slot);
    return true;
}

bool Enemy::equipCreatedWeaponMaybe(s32 slot, ksys::act::WeaponBase* weapon) {
    if (!getWeapons()->equipCreatedWeapon(slot, weapon))
        return false;

    getWeaponSlotLink(slot).acquire(weapon, false);
    mEquippedWeaponMask.setBit(slot);
    return true;
}

bool Enemy::isWeaponSlotLostMaybe(s32 slot) {
    if (!isWeaponSlotTakenByPlayerMaybe(slot))
        return false;

    auto* weapon =
        sead::DynamicCast<ksys::act::WeaponBase>(getWeaponSlotLink(slot).getProc(nullptr, nullptr));
    if (!weapon)
        return false;

    if (!weapon->hasParentActor())
        return false;

    return !weapon->mParentLink.hasProcById(this);
}

}  // namespace uking::act
