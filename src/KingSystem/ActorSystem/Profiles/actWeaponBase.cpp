#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include <cstring>
#include <heap/seadHeapMgr.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/actWeaponGlobal.h"
#include "KingSystem/Ecosystem/ecoLevelSensor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"

namespace ksys::act {

WeaponBase::WeaponBase(const BaseProc::CreateArg& arg) : Actor(arg) {
    mJobPriority = 3;
}

// NON_MATCHING: the destruction sequence is identical, but the compiler keeps the member
// addresses in fewer saved registers and recomputes them, producing a smaller stack frame.
WeaponBase::~WeaponBase() {}

bool WeaponBase::hasParentActor_() {
    return mParentLink.hasProc();
}

bool WeaponBase::hasParentActor() {
    return hasParentActor_();
}

bool WeaponBase::isParentEqualToById(BaseProc* proc) {
    return mParentLink.hasProcById(proc);
}

bool WeaponBase::isParentEqual(const BaseProcLink& link) {
    return mParentLink == link;
}

bool WeaponBase::isParentPlayer() {
    return false;
}

bool WeaponBase::resetEquipState() {
    if (!isDamageCalcDelegatedToParent())
        return false;
    if (isStateUnequipping())
        return false;

    mState = 0;
    mDropPending = false;
    return true;
}

bool WeaponBase::isThrown() {
    return false;
}

bool WeaponBase::isBowChargeActive() {
    return false;
}

bool WeaponBase::isDamageCalcDelegatedToParent() {
    return mDamageCalcDelegatedToParent;
}

bool WeaponBase::isDropPending() {
    return mDropPending;
}

bool WeaponBase::hasParamMaybe(const sead::SafeString& name) {
    return false;
}

void WeaponBase::setEquipFlagMaybe(bool on) {
    mFlags.changeBit(Flag::IsEquipped, on);
}

bool WeaponBase::isEquipFlagSetMaybe() {
    return mFlags.isOnBit(Flag::IsEquipped);
}

bool WeaponBase::isMagneGrabbed() {
    return false;
}

bool WeaponBase::isAlwaysFalseMaybe() {
    return false;
}

bool WeaponBase::isFlagMaybe() {
    return false;
}

bool WeaponBase::isParentRespawnFadedOutMaybe() {
    return false;
}

bool WeaponBase::isFlagForDeleteMaybe() {
    return false;
}

bool WeaponBase::hasCanPullGiantObjectTag() {
    return mActorParam->getRes().mActorLink->hasTag(tags::CanPullOutGiantObject);
}

void WeaponBase::spawnExtraActor1() {
    sead::SafeString name = getPodName();
    if (name.isEmpty())
        return;

    sead::Heap* heap = sead::HeapMgr::instance()->findContainHeap(this);

    InstParamPack params;
    if (mActorFlags2.isOn(ActorFlag2::PlayerControl))
        params->addPlayerControl();
    params->addResourceLane(2);

    ActorCreator::instance()->requestCreateActor(name.cstr(), heap, &mExtraActorHandle, &params,
                                                 nullptr, 2);
}

void WeaponBase::spawnExtraActor2() {
    sead::SafeString name = getQuiverName();
    if (name.isEmpty())
        return;

    sead::Heap* heap = sead::HeapMgr::instance()->findContainHeap(this);

    InstParamPack params;
    if (mActorFlags2.isOn(ActorFlag2::PlayerControl))
        params->addPlayerControl();

    ActorCreator::instance()->requestCreateActor(name.cstr(), heap, &mExtraActorHandle, &params,
                                                 nullptr, 1);
}

bool WeaponBase::areExtraActorsReady() const {
    if (getPodName().isEmpty() && getQuiverName().isEmpty())
        return true;

    if (!mExtraActorHandle.isAllocatedOrFailed())
        return true;

    if (mExtraActorHandle.isProcReady())
        return true;

    return mExtraActorHandle.hasProcCreationFailed();
}

void WeaponBase::onEnterDelete_() {
    Actor::onEnterDelete_();
}

// NON_MATCHING: identical logic and calls; the compiler only differs in code generation --
// it merges adjacent stores of vector components and folds the vector negation into the
// multiply differently, and schedules the store/address computations differently.
bool WeaponBase::applyDrop() {
    mDrawDistanceFlags.setBit(0);

    sead::Vector3f pos = mMtx.getTranslation();

    if (mDropAtPos) {
        if (phys::RigidBody* body = mMainBody) {
            sead::Matrix34f mtx = body->getTransform();
            mtx.setTranslation(mDropPos);
            body->setTransform(mtx);
            setMtx(mtx, false, true);
            pos = mtx.getTranslation();
            if (mPhysics)
                mPhysics->setMtxAndScale(mtx, false, false, mScale.x);
            body->setLinearVelocity(sead::Vector3f::zero);
            body->setAngularVelocity(sead::Vector3f::zero);
        }
        mDropAtPos = false;
    }

    bool result;
    if (mPorchDrop) {
        if (phys::RigidBody* body = mMainBody) {
            ActorLinkConstDataAccess accessor;
            acquireActor(&mParentLink, &accessor);
            sead::Matrix34f mtx;
            memcpy(&mtx, &accessor.getActorMtx(), 0x2c);
            mtx.setTranslation(mDropPos);
            calcPorchDropMtx(mtx, this);
            body->setTransform(mtx);
            setMtx(mtx, false, true);
            pos = mtx.getTranslation();
            if (mPhysics)
                mPhysics->setMtxAndScale(mtx, false, false, mScale.x);
            body->setLinearVelocity(sead::Vector3f::zero);
            body->setAngularVelocity(sead::Vector3f::zero);
        }
        mPorchDrop = false;

        if (isMasterSword())
            masterSwordReturnToForest();

        setVelocity(mDropVelocity);
        resetModelFlagsMaybe();
        result = false;
    } else if (mDropFromHand) {
        if (mThrowWithRawVelocity)
            setVelocity(mDropVelocity);
        else
            setThrowVelocity(mDropVelocity);

        onThrown();
        mDropFromHand = false;
        mThrowWithRawVelocity = false;
        resetModelFlagsMaybe();

        if (!isParentPlayer()) {
            result = false;
        } else {
            sead::Vector3f vel = mDropVelocity;
            if (phys::RigidBody* body = getThrowRigidBody()) {
                body->getLinearVelocity(&vel);
                vel = vel * 0.033333335f;
            }
            result = drop_(pos, vel, true);
        }
    } else {
        if (mDropSpins) {
            sead::Vector3f ang = sead::Vector3f::ey;
            f32 angle = 0.5235988f;
            if (gWeaponGlobal && gWeaponGlobal->mSub)
                angle = gWeaponGlobal->mSub->mDropSpinAngle * 0.017453292f;

            ang = ang * -angle;
            setAngularVelocity(ang);
        }

        setVelocity(mDropVelocity);
        resetModelFlagsMaybe();
        sead::Vector3f vel = mDropVelocity;
        result = drop_(pos, vel, false);
    }

    BaseProc* parent = mParentLink.getProc(nullptr, this);
    if (auto* actor = sead::DynamicCast<Actor>(parent)) {
        if (auto* weapons = actor->getWeapons())
            weapons->resetBaseProcLinkForActor(this);
    }

    mParentLink.reset();
    mExtraActorLink.reset();

    if (mExtraActorHandle.isAllocatedOrFailed())
        mExtraActorHandle.deleteProc();

    mState = 0xff;
    return result;
}

void WeaponBase::requestCreateWeaponActor(const char* actor, const sead::Matrix34f& matrix,
                                          f32 scale, sead::Heap* heap,
                                          ksys::act::BaseProcHandle* handle, s32 life,
                                          ksys::act::InstParamPack* params_in, s32 task_lane_id) {
    ksys::act::InstParamPack params;
    if (params_in) {
        params = *params_in;
    }

    ksys::act::ActorCreator::addScale(params, scale);
    params->add(life, "Life");
    params->addMatrix(matrix);
    ksys::act::ActorCreator::instance()->requestCreateActor(actor, heap, handle, &params, nullptr,
                                                            task_lane_id);
}

eco::WeaponModifier getRandomWeaponModifier(s32 judge_type,
                                            const sead::SafeString& unit_config_name) {
    InfoData* info_data = InfoData::instance();
    if (!info_data)
        return eco::WeaponModifier::None;

    const f32 sharp_weapon_per = getWeaponCommonSharpWeaponPer(info_data, unit_config_name.cstr());

    // Any judge type other than 1 keeps the modifier it was given.
    if (judge_type != 1)
        return static_cast<eco::WeaponModifier>(judge_type);

    if (sharp_weapon_per <= 0.0f)
        return eco::WeaponModifier::None;

    const f32 value = sead::GlobalRandom::instance()->getF32() * 100.0f;
    if (value > sharp_weapon_per)
        return eco::WeaponModifier::None;

    const bool is_get = map::checkIsGetSameGroupActorName(unit_config_name, true);
    return is_get ? eco::WeaponModifier::Blue : eco::WeaponModifier::None;
}

// NON_MATCHING: instruction scheduling only. The saved incoming arguments are spilt to the
// callee-saved registers in a different order (the scale argument is saved earlier than in the
// original); the instruction sequence is otherwise identical.
Actor* createWeaponND(const char* name, const sead::Matrix34f& mtx, sead::Heap* heap,
                      bool sleep_after_init, bool no_display, s32 life, InstParamPack* params_in,
                      f32 scale) {
    ksys::act::InstParamPack params;
    if (params_in)
        params = *params_in;

    ksys::act::ActorCreator::addScale(params, scale);
    params->add(life, "Life");
    if (no_display)
        params->addNoDisplay();

    auto* proc =
        ActorCreator::instance()->createActor(name, heap, &params, sleep_after_init, false);
    auto* actor = sead::DynamicCast<Actor>(proc);
    if (!actor && proc)
        proc->deleteLater(BaseProc::DeleteReason::Normal);

    if (actor)
        actor->setMatrix(mtx, nullptr);
    return actor;
}

}  // namespace ksys::act
