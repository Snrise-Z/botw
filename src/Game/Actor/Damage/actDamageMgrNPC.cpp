#include "Game/Actor/Damage/actDamageMgrNPC.h"

#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actImpulseBaseProcLink.h"

namespace uking::act {

DamageMgrNPC::DamageMgrNPC(ksys::act::Actor* actor)
    : DamageManagerBase(actor), mWeaponHitNoDamage(*actor) {}

s32 DamageMgrNPC::getNumCallbacks() {
    return 3;
}

void DamageMgrNPC::resetDamage() {
    DamageManagerBase::resetDamage();
    resetDamageInfo();
    mWindHitDirection.set(0.0f, 0.0f, 0.0f);
}

namespace {

// An actor without an impulse record uses the same defaults as a newly created record.
const sead::Vector3f& getImpulseDirection(const ksys::act::Actor* actor) {
    const auto* impulse = actor->getImpulseBaseProcLink();
    if (!impulse)
        return sead::Vector3f::ez;
    return impulse->mDirection;
}

const sead::Matrix34f& getImpulseSourceMtx(const ksys::act::Actor* actor) {
    const auto* impulse = actor->getImpulseBaseProcLink();
    if (!impulse)
        return sead::Matrix34f::ident;
    return impulse->mSourceMtx;
}

const sead::Vector3f& getImpulseHitPosition(const ksys::act::Actor* actor) {
    const auto* impulse = actor->getImpulseBaseProcLink();
    if (!impulse)
        return sead::Vector3f::zero;
    return impulse->mHitPosition;
}

}  // namespace

inline void DamageMgrNPC::getWindHitDirection(sead::Vector3f* dir) const {
    if (mWindHitDirection.squaredLength() > 0.0f)
        *dir = mWindHitDirection;
    else
        *dir = -mActor->getMtx().getBase(2);
}

// NON_MATCHING: the compiler shares the final Z store with the negated forward vector case,
// flipping its sign bit rather than negating that component separately.
bool DamageMgrNPC::getDamageDir(sead::Vector3f* dir) {
    switch (mDamageCause) {
    case SensorAttack: {
        const auto* info = getSensorAttackInfo(mActor, 0);
        if (!info)
            return false;
        *dir = info->mNormal;
        return true;
    }
    case Impulse:
        *dir = getImpulseDirection(mActor);
        return true;
    case Wind:
        getWindHitDirection(dir);
        return true;
    default:
        return false;
    }
}

bool DamageMgrNPC::getHitDirection(sead::Vector3f* dir) {
    switch (mDamageCause) {
    case SensorAttack:
        if (const auto* info = getSensorAttackInfo(mActor, 0)) {
            *dir = info->mDir;
            return true;
        }
        // Unlike getDamageDir, a missing sensor hit uses the wind direction fallback.
        [[fallthrough]];
    case Wind:
        getWindHitDirection(dir);
        return true;
    case Impulse:
        *dir = getImpulseDirection(mActor);
        return true;
    default:
        return false;
    }
}

bool DamageMgrNPC::getAttackSourceMtx(sead::Matrix34f* mtx) {
    switch (mDamageCause) {
    case SensorAttack: {
        const auto* info = getSensorAttackInfo(mActor, 0);
        if (!info)
            return false;
        *mtx = info->mMtx;
        return true;
    }
    case Impulse:
        *mtx = getImpulseSourceMtx(mActor);
        return true;
    default:
        *mtx = sead::Matrix34f::ident;
        return false;
    }
}

// NON_MATCHING: the compiler merges the missing sensor and impulse cases into one dummy link
// call instead of separate tail calls and sets up the stack frame before testing the cause.
ksys::act::BaseProcLink* DamageMgrNPC::getAttacker() {
    switch (mDamageCause) {
    case SensorAttack:
        if (auto* info = getSensorAttackInfo(mActor, 0))
            return &info->mAttackerLink;
        break;
    case Impulse:
        if (auto* impulse = mActor->getImpulseBaseProcLink())
            return &impulse->mLink;
        break;
    }
    return &ksys::act::getDummyBaseProcLink();
}

// NON_MATCHING: as in getAttacker, the dummy link fallback is a single call with the stack
// frame set up on entry rather than two tail calls and a frame only for the sensor lookup.
ksys::act::BaseProcLink* DamageMgrNPC::getDamageSourceProcLink() {
    switch (mDamageCause) {
    case SensorAttack:
        if (auto* info = getSensorAttackInfo(mActor, 0))
            return &info->mDamageSourceLink;
        break;
    case Impulse:
        if (auto* impulse = mActor->getImpulseBaseProcLink())
            return &impulse->mLink;
        break;
    }
    return &ksys::act::getDummyBaseProcLink();
}

const ksys::phys::MaterialMask* DamageMgrNPC::getAttackOtherMaterialMask() {
    if (mDamageCause != SensorAttack)
        return nullptr;
    const auto* info = getSensorAttackInfo(mActor, 0);
    if (!info)
        return nullptr;
    return &info->mAttackerMaterialMask;
}

bool DamageMgrNPC::getPosition(sead::Vector3f* pos) {
    switch (mDamageCause) {
    case SensorAttack: {
        const auto* info = getSensorAttackInfo(mActor, 0);
        if (!info)
            return false;
        *pos = info->mPosition;
        return true;
    }
    case Impulse:
        *pos = getImpulseHitPosition(mActor);
        return true;
    case Wind:
        mActor->getMtx().getTranslation(*pos);
        if (mWindHitDirection.squaredLength() > 0.0f)
            *pos -= mWindHitDirection * 0.4f;
        return true;
    default:
        return false;
    }
}

s32 DamageMgrNPC::getAttackInfoFlagFC() {
    if (mDamageCause != SensorAttack)
        return 0;
    const auto* info = getSensorAttackInfo(mActor, 0);
    return info ? info->mFlags & 1 : 0;
}

s32 DamageMgrNPC::getAttackDirType(s32* out) {
    *out = -1;
    if (mDamageCause != SensorAttack)
        return false;
    const auto* info = getSensorAttackInfo(mActor, 0);
    if (!info)
        return false;
    *out = s32(info->mDirType);
    return true;
}

}  // namespace uking::act
