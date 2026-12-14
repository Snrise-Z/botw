#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include <cstring>
#include <heap/seadHeapMgr.h>
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/actWeaponGlobal.h"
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

bool WeaponBase::m182() {
    if (!m186())
        return false;
    if (m188())
        return false;

    mState = 0;
    mDropPending = false;
    return true;
}

bool WeaponBase::m183() {
    return false;
}

bool WeaponBase::m184() {
    return false;
}

bool WeaponBase::m186() {
    return mDamageCalcDelegatedToParent;
}

bool WeaponBase::m187() {
    return mDropPending;
}

bool WeaponBase::m196() {
    return false;
}

void WeaponBase::m202(bool on) {
    mFlags.changeBit(0, on);
}

bool WeaponBase::m203() {
    return mFlags.isOnBit(0);
}

bool WeaponBase::m205() {
    return false;
}

bool WeaponBase::m210() {
    return false;
}

bool WeaponBase::m225() {
    return false;
}

bool WeaponBase::m226() {
    return false;
}

bool WeaponBase::m239() {
    return false;
}

bool WeaponBase::hasCanPullGiantObjectTag() {
    return mActorParam->getRes().mActorLink->hasTag(tags::CanPullOutGiantObject);
}

void WeaponBase::spawnExtraActor1() {
    sead::SafeString name = m159();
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
    sead::SafeString name = m160();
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
    if (m159().isEmpty() && m160().isEmpty())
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
bool WeaponBase::m199_drop() {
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
            m249(mtx, this);
            body->setTransform(mtx);
            setMtx(mtx, false, true);
            pos = mtx.getTranslation();
            if (mPhysics)
                mPhysics->setMtxAndScale(mtx, false, false, mScale.x);
            body->setLinearVelocity(sead::Vector3f::zero);
            body->setAngularVelocity(sead::Vector3f::zero);
        }
        mPorchDrop = false;

        if (m219())
            m220();

        setVelocity(mDropVelocity);
        x_0();
        result = false;
    } else if (mDropFromHand) {
        if (mThrowWithRawVelocity)
            setVelocity(mDropVelocity);
        else
            m209(mDropVelocity);

        m207();
        mDropFromHand = false;
        mThrowWithRawVelocity = false;
        x_0();

        if (!m157()) {
            result = false;
        } else {
            sead::Vector3f vel = mDropVelocity;
            if (phys::RigidBody* body = m221()) {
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
        x_0();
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

}  // namespace ksys::act
